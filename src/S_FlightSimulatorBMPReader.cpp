#include "S_FlightSimulatorBMPReader.h"
#include <QFile>
#include <squish.h>
//#include <QDebug>

#define S_MAKE_WORD(A, B) (A | (B << 8))
#define S_MAKE_DWORD(A, B, C, D) (A | (B << 8) | (C << 16) | (D << 24))

// old Windows/OS2 BMP size
#define S_BMP_OLD 12

struct S_BMP_FILEHEADER { // BMP file header
    quint16 bfType;     // "BM"
    quint32 bfSize;       // size of file
    quint16 bfReserved1;
    quint16 bfReserved2;
    quint32 bfOffBits;    // pointer to the pixmap bits
};

struct S_BMP_INFOHEADER { // BMP information header
    quint32 biSize;          // size of this struct
    quint32 biWidth;         // pixmap width
    quint32 biHeight;        // pixmap height
    quint16 biPlanes;        // should be 1
    quint16 biBitCount;      // number of bits per pixel
    quint32 biCompression;   // compression method
    quint32 biSizeImage;     // size of image
    quint32 biXPelsPerMeter; // horizontal resolution
    quint32 biYPelsPerMeter; // vertical resolution
    quint32 biClrUsed;       // number of colors used
    quint32 biClrImportant;  // number of important colors
};

struct S_BMP_FSXHEADER { // BMP FSX header
    quint32 Format;      // Format is always {'F', 'S', '7', '0'}.
    quint32 Version;     // Version is always 20
    quint8 Reserved1;
    quint8 Alpha;        // Set to 1 if the BMP has an alpha layer
    quint8 Reserved2;
    quint8 Reserved3;
    quint8 HasBorder;    // Set to 1 is the BMP has a 1 pixel border
    quint16 NbMips;      // The number of mips
    quint32 Reserved4;
};

S_FlightSimulatorBMPReader::S_FlightSimulatorBMPReader(QObject *parent) : QObject(parent)
{
}

S_FlightSimulatorBMPReader::S_FlightSimulatorBMPReader()
{
    setFileName("", false);
}

S_FlightSimulatorBMPReader::S_FlightSimulatorBMPReader(const QString& fileName, bool verticalMirrorSourceTile)
{
    setFileName(fileName, verticalMirrorSourceTile);
}

void S_FlightSimulatorBMPReader::setFileName(const QString& fileName, bool verticalMirrorSourceTile)
{
    m_fileName = fileName;
    setErrorMessage("");
    setNullImage();
    m_verticalMirrorSourceTile = verticalMirrorSourceTile;
}

void S_FlightSimulatorBMPReader::setErrorMessage(const QString& errorMessage)
{
    m_errorMessage = errorMessage;
}

QString S_FlightSimulatorBMPReader::getErrorMessage()
{
    return m_errorMessage;
}

bool S_FlightSimulatorBMPReader::readImage(const QString& fileName, bool verticalMirrorSourceTile)
{
    setFileName(fileName, verticalMirrorSourceTile);
    return startRead();
}

bool S_FlightSimulatorBMPReader::readImage()
{
    setErrorMessage("");
    setNullImage();
    return startRead();
}

void S_FlightSimulatorBMPReader::setNullImage()
{
    m_image = QImage();
    m_imageFormat = ImageFormat_Invalid;
    m_imageIsOpaque = false;
    m_imageIsTransparent = false;
}

bool S_FlightSimulatorBMPReader::startRead()
{
    QFile bmp_file(m_fileName);
    if(!bmp_file.exists())
    {
//        qDebug() << m_fileName;
        setErrorMessage(tr("File not exists"));
        return false;
    }
    if(!bmp_file.open(QIODevice::ReadOnly))
    {
        setErrorMessage(tr("File opening error"));
        return false;
    }

    QDataStream bmp_file_stream(&bmp_file);
    bmp_file_stream.setByteOrder(QDataStream::LittleEndian);
    bool result = continueRead(bmp_file_stream);
    bmp_file.close();
//    if(!result)
//    {
//        sdf
//        QImage tmpImage(m_fileName, "BMP");

//        if(tmpImage.isNull())
//        {
//            qDebug() << m_fileName << " - Null";
//        }
//        else
//            qDebug() << m_fileName << " F " << tmpImage.format() << " A " << tmpImage.hasAlphaChannel();


//        m_imageFormat = ImageFormat_Invalid;
//    }
    return result;
}

bool S_FlightSimulatorBMPReader::continueRead(QDataStream& bmp_file_stream)
{
    // Read BMP file header
    S_BMP_FILEHEADER bmp_file_header;
    bmp_file_stream >> bmp_file_header.bfType >> bmp_file_header.bfSize >> bmp_file_header.bfReserved1 >> \
                       bmp_file_header.bfReserved2 >> bmp_file_header.bfOffBits;
    if(bmp_file_stream.status() != QDataStream::Ok)
    {
        setErrorMessage(tr("BMP file header reading error"));
        return false;
    }

    if(bmp_file_header.bfType != S_MAKE_WORD('B', 'M'))
    {
        setErrorMessage(tr("File is not BMP file"));
        return false;
    }

    // Read BMP info header
    S_BMP_INFOHEADER bmp_info_header;
    bmp_file_stream >> bmp_info_header.biSize >> bmp_info_header.biWidth >> bmp_info_header.biHeight >> \
                       bmp_info_header.biPlanes >> bmp_info_header.biBitCount >> \
                       bmp_info_header.biCompression >> bmp_info_header.biSizeImage >> \
                       bmp_info_header.biXPelsPerMeter >> bmp_info_header.biYPelsPerMeter >> \
                       bmp_info_header.biClrUsed >> bmp_info_header.biClrImportant;
    if(bmp_file_stream.status() != QDataStream::Ok)
    {
        setErrorMessage(tr("BMP info header reading error"));
        return false;
    }
    if(bmp_info_header.biSize != 40)
    {
        setErrorMessage(tr("Unsupported BMP info header size"));
        return false;
    }

    quint32 width = bmp_info_header.biWidth;
    quint32 height = bmp_info_header.biHeight;
    quint32 pixels_count = width * height;

    int compressed_image_size = pixels_count;

    int flags = 0;
    bool vertical_mirror = m_verticalMirrorSourceTile;
    bool imageIsDxt = false;
    if(bmp_info_header.biCompression == S_MAKE_DWORD('D', 'X', 'T', '1'))
    {
        flags = squish::kDxt1;
        compressed_image_size >>= 1;
        vertical_mirror = !vertical_mirror;
        m_imageFormat = ImageFormat_DXT1;
        imageIsDxt = true;
//        qDebug() << m_fileName << " DXT1";
    }
    else if(bmp_info_header.biCompression == S_MAKE_DWORD('D', 'X', 'T', '3'))
    {
        flags = squish::kDxt3;
        vertical_mirror = !vertical_mirror;
        m_imageFormat = ImageFormat_DXT3;
        imageIsDxt = true;
//        qDebug() << m_fileName << " DXT3";
    }
    else if(bmp_info_header.biCompression == S_MAKE_DWORD('D', 'X', 'T', '5'))
    {
        flags = squish::kDxt5;
        vertical_mirror = !vertical_mirror;
        m_imageFormat = ImageFormat_DXT5;
        imageIsDxt = true;
//        qDebug() << m_fileName << " DXT4";
    }
    else if(bmp_info_header.biCompression == 0 && bmp_info_header.biBitCount == 8)
    {
//        vertical_mirror = !vertical_mirror;
//        qDebug() << m_fileName << " 8-BIT";
        m_imageFormat = ImageFormat_Indexed8;
    }
    else if(bmp_info_header.biCompression != 0 || bmp_info_header.biBitCount != 8)
    {
        setErrorMessage(tr("Unsupported image compression type"));
        return false;
    }

    quint32 width_pow_of_2 = 0;
    bool is_width_pow_of_2;
    { // Block
        quint32 tmp_width = 1;
        while(tmp_width < width)
        {
            tmp_width <<= 1;
            width_pow_of_2++;
        }
        is_width_pow_of_2 = (tmp_width == width);
    }

    quint32 height_minus_1 = height - 1;

    uchar* data;
    static const char* bmp_offset_is_incorrect = QT_TR_NOOP("BMP offset to the bitmap bits is incorrect");
    if(imageIsDxt) // DXT1, DXT3, DXT5
    {
        // Read BMP FSX header
        S_BMP_FSXHEADER bmp_fsx_header;
        bmp_file_stream >> bmp_fsx_header.Format >> bmp_fsx_header.Version >> bmp_fsx_header.Reserved1 >> \
                           bmp_fsx_header.Alpha >> bmp_fsx_header.Reserved2 >> bmp_fsx_header.Reserved3 >> \
                           bmp_fsx_header.HasBorder >> bmp_fsx_header.NbMips >> bmp_fsx_header.Reserved4;
        if(bmp_file_stream.status() != QDataStream::Ok)
        {
            setErrorMessage(tr("FS BMP header reading error"));
            return false;
        }

        if (bmp_fsx_header.Format != S_MAKE_DWORD('F', 'S', '7', '0'))
        {
            setErrorMessage(tr("Unsupported FS BMP format"));
            return false;
        }
        if (bmp_fsx_header.Version != 20)
        {
            setErrorMessage(tr("Unsupported FS BMP version"));
            return false;
        }

        if(bmp_file_header.bfOffBits > 73) // Three headers 14 + 40 + 19
            bmp_file_stream.skipRawData(bmp_file_header.bfOffBits - 73);
        else if(bmp_file_header.bfOffBits < 73)
        {
            setErrorMessage(tr(bmp_offset_is_incorrect));
            return false;
        }

        char* compressed_data = new char[compressed_image_size];
        if(bmp_file_stream.readRawData(compressed_data, compressed_image_size) != compressed_image_size)
        {
            delete compressed_data;
            setErrorMessage(tr("Compressed image reading error"));
            return false;
        }

        data = new uchar[pixels_count << 2];
        squish::DecompressImage(data, width, height, compressed_data, flags);
        delete compressed_data;
    }
    else // Indexed 8
    {
        int ncols = bmp_info_header.biClrUsed ? bmp_info_header.biClrUsed : 1 << bmp_info_header.biBitCount;
        if (ncols > 256) // sanity check - don't run out of mem if color table is broken
        {
            setErrorMessage(tr("8-bit BMP image color table is broken"));
            return false;
        }

        int color_table_size = (ncols << 2);
        uchar* color_table = new uchar[color_table_size];
        if(bmp_file_stream.readRawData((char*)color_table, color_table_size) != color_table_size)
        {
            delete color_table;
            setErrorMessage(tr("Image color table reading error"));
            return false;
        }
        quint32 offsetToData = 14 + 40 + color_table_size;

        if(bmp_file_header.bfOffBits > offsetToData) // Two headers 14 + 40 + Color Table
            bmp_file_stream.skipRawData(bmp_file_header.bfOffBits - offsetToData);
        else if(bmp_file_header.bfOffBits < offsetToData)
        {
            delete color_table;
            setErrorMessage(tr(bmp_offset_is_incorrect));
            return false;
        }

        // Scan color table for alpha channel
        bool colorTableColorsIsOpaque = true;
        for(int c = 0; c < ncols; ++c)
            if(color_table[(c << 2) + 3] != 0)
            {
                colorTableColorsIsOpaque = false;
                break;
            }
        if(colorTableColorsIsOpaque)
            for(int c = 0; c < ncols; ++c)
            {
                uchar& alphaPointer = color_table[(c << 2) + 3];
                alphaPointer = 0xFF - alphaPointer;
            }

        int padding = (width % 4);
        if(padding != 0)
            padding = 4 - padding;
        int width_dword_aligned = width + (width % 4);
        uchar* scan_line = new uchar[width_dword_aligned];
        data = new uchar[pixels_count << 2];
        for(quint32 y = 0; y < height; ++y)
        {
            if(bmp_file_stream.readRawData((char*)scan_line, width_dword_aligned) != width_dword_aligned)
            {
                delete color_table;
                delete data;
                delete scan_line;
                setErrorMessage(tr("8-bit image reading error"));
                return false;
            }
            for(quint32 x = 0; x < width; ++x)
            {
                quint32 color_index = scan_line[x];
                color_index <<= 2;
                quint32 pixel_offset = ((x + (is_width_pow_of_2 ? y << width_pow_of_2 : y * width)) << 2);
                data[pixel_offset] = color_table[color_index + 2];
                data[pixel_offset + 1] = color_table[color_index + 1];
                data[pixel_offset + 2] = color_table[color_index];
                data[pixel_offset + 3] = color_table[color_index + 3];
//                qDebug() << "RGBA " << color_table[color_index + 2] << " " << color_table[color_index + 1] << " " << color_table[color_index + 0] << " " << color_table[color_index + 3];
            }

        }

        delete color_table;
        delete scan_line;
    }

    m_image = QImage(width, height, QImage::Format_ARGB32);
    m_imageIsOpaque = true;
    m_imageIsTransparent = true;

    for(quint32 x = 0; x < width; ++x)
        for(quint32 y = 0; y < height; ++y)
        {
            quint32 pixel_offset = ((x + (is_width_pow_of_2 ? y << width_pow_of_2 : y * width)) << 2);
            uchar alpha_value = data[pixel_offset + 3];
            m_image.setPixel(x, (vertical_mirror ? height_minus_1 - y : y), qRgba(data[pixel_offset], data[pixel_offset + 1], data[pixel_offset + 2], alpha_value));
//            m_image.setPixel(x, (vertical_mirror ? height_minus_1 - y : y ), qRgba(data[pixel_offset], data[pixel_offset + 1], data[pixel_offset + 2], alpha_value));
//            if(alpha_value == 0x00)
//                m_image.setPixel(x, (vertical_mirror ? height_minus_1 - y : y ), qRgba(127, 127, 127, alpha_value));
//            else
//                m_image.setPixel(x, (vertical_mirror ? height_minus_1 - y : y ), qRgba(data[pixel_offset], data[pixel_offset + 1], data[pixel_offset + 2], alpha_value));

            if(m_imageIsOpaque && alpha_value != 0xFF)
                m_imageIsOpaque = false;

            if(m_imageIsTransparent && alpha_value != 0x00)
                m_imageIsTransparent = false;
        }

    delete data;
    return true;
}

S_Image S_FlightSimulatorBMPReader::getImage()
{
//    qDebug() << "Tile: " << m_fileName << " - " << QString::number(m_imageIsOpaque);
    return S_Image(m_image, m_imageIsOpaque, m_imageIsTransparent);
}

bool S_FlightSimulatorBMPReader::isImageOpaque()
{
    return m_imageIsOpaque;
}

bool S_FlightSimulatorBMPReader::isImageTransparent()
{
    return m_imageIsTransparent;
}

S_FlightSimulatorBMPReader::ImageFormat S_FlightSimulatorBMPReader::getImageFormat()
{
    return m_imageFormat;
}
