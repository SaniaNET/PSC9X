#include "S_Image.h"

S_Image::S_Image(QObject *parent) :
    QObject(parent)
{
    setNullData();

    m_imageIsSaved = false;
}

S_Image::S_Image(bool imageIsSaved)
{
    setNullData();

    m_imageIsSaved = imageIsSaved;
}

void S_Image::setNullData()
{
    m_image = QImage();
    m_imageIsOpaque = false;
    m_imageIsTransparent = false;

    setImageSizeIsNotMultiple();
}

S_Image::~S_Image()
{

}

S_Image::S_Image(QImage image, bool imageIsOpaque, bool imageIsTransparent, QObject *parent) :
    QObject(parent)
{
    m_image = image;
    m_imageIsOpaque = imageIsOpaque;
    m_imageIsTransparent = imageIsTransparent;

    int imageSize = m_image.width();
    if(imageSize == m_image.height() && imageSize >= 256)
    {
        int tmpSize = 256;
        int imageSizeMultiplicity = 0;
        while(tmpSize < imageSize)
        {
            tmpSize <<= 1;
            imageSizeMultiplicity++;
        }

        if(tmpSize == imageSize)
        {
            m_imageSizeIsMultiple = true;
            m_imageSizeMultiplicity = imageSizeMultiplicity;
        }
        else
        {
            setImageSizeIsNotMultiple();
        }
    }
    else
    {
        setImageSizeIsNotMultiple();
    }

    m_imageIsSaved = false;
}

S_Image::S_Image(QImage image, bool imageIsOpaque, bool imageIsTransparent, int imageSizeMultiplicity, QObject *parent) :
    QObject(parent)
{
    m_image = image;
    m_imageIsOpaque = imageIsOpaque;
    m_imageIsTransparent = imageIsTransparent;

    m_imageSizeIsMultiple = true;
    m_imageSizeMultiplicity = imageSizeMultiplicity;

    m_imageIsSaved = false;
}

void S_Image::setImageSizeIsNotMultiple()
{
    m_imageSizeIsMultiple = false;
    m_imageSizeMultiplicity = 0;
}

S_Image::S_Image(const S_Image& s_image) :
    QObject(s_image.parent())
{
    copyImageData(s_image);
}

S_Image& S_Image::operator=(const S_Image& s_image)
{
    copyImageData(s_image);
    return *this;
}

void S_Image::copyImageData(const S_Image& s_image)
{
    m_image = s_image.getImage();
    m_imageIsOpaque = s_image.isImageOpaque();
    m_imageIsTransparent = s_image.isImageTransparent();
    m_imageSizeIsMultiple = s_image.isImageSizeMultiple();
    m_imageSizeMultiplicity = s_image.getImageSizeMultiplicity();
    m_seasonMonths = s_image.getSeasonMonths();

    m_imageIsSaved = s_image.isImageSaved();
}

bool S_Image::isNull()
{
    return m_image.isNull();
}

const QImage S_Image::getImage() const
{
    return m_image;
}

const bool S_Image::isImageOpaque() const
{
    return m_imageIsOpaque;
}

const bool S_Image::isImageTransparent() const
{
    return m_imageIsTransparent;
}

const bool S_Image::isImageSizeMultiple() const
{
    return m_imageSizeIsMultiple;
}

const int S_Image::getImageSizeMultiplicity() const
{
    return m_imageSizeMultiplicity;
}

const bool S_Image::isImageSaved() const
{
    return m_imageIsSaved;
}

const S_IntVector S_Image::getSeasonMonths() const
{
    return m_seasonMonths;
}

void S_Image::setSeasonMonths(const S_IntVector& seasonMonths)
{
    m_seasonMonths = seasonMonths;
}

QImage* S_Image::getImagePointer()
{
    return &m_image;
}
