#ifndef S_FLIGHTSIMULATORBMPREADER_H
#define S_FLIGHTSIMULATORBMPREADER_H

#include <QObject>
#include <QString>
#include <QImage>
#include <QDataStream>
#include "S_Image.h"

class S_FlightSimulatorBMPReader : public QObject
{
    Q_OBJECT
public:
    enum ImageFormat {
        ImageFormat_Invalid,
        ImageFormat_Unknown,
        ImageFormat_DXT1,
        ImageFormat_DXT3,
        ImageFormat_DXT5,
        ImageFormat_Indexed8
    };

    explicit S_FlightSimulatorBMPReader(QObject *parent = 0);
    S_FlightSimulatorBMPReader();
    S_FlightSimulatorBMPReader(const QString& fileName, bool verticalMirrorSourceTile);
    bool readImage(const QString& fileName, bool verticalMirrorSourceTile);
    bool readImage();
    QString getErrorMessage();
    bool isImageOpaque();
    bool isImageTransparent();
    S_Image getImage();
    ImageFormat getImageFormat();

private:
    void setFileName(const QString& fileName, bool verticalMirrorSourceTile);
    void setErrorMessage(const QString& errorMessage);
    void setNullImage();
    bool startRead();
    bool continueRead(QDataStream& bmp_file_stream);

    QString m_fileName;
    QImage m_image;
    QString m_errorMessage;
    bool m_imageIsOpaque;
    bool m_imageIsTransparent;
    ImageFormat m_imageFormat;
    bool m_verticalMirrorSourceTile;
};

#endif // S_FLIGHTSIMULATORBMPREADER_H
