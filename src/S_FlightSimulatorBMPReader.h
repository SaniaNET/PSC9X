#ifndef S_FLIGHTSIMULATORBMPREADER_H
#define S_FLIGHTSIMULATORBMPREADER_H

#include <QObject>
#include <QString>
#include <QImage>
#include <QDataStream>

class S_FlightSimulatorBMPReader : public QObject
{
    Q_OBJECT
public:
    enum ImageFormat {
        ImageFormat_Invalid,
        ImageFormat_Unknown,
        ImageFormat_DXT1,
        ImageFormat_DXT3,
        ImageFormat_DXT5
    };

    explicit S_FlightSimulatorBMPReader(QObject *parent = 0);
    S_FlightSimulatorBMPReader();
    S_FlightSimulatorBMPReader(QString fileName);
    bool readImage(QString fileName);
    bool readImage();
    QString getErrorMessage();
    bool isImageOpaque();
    bool isImageTransparent();
    QImage getImage();
    ImageFormat getImageFormat();

private:
    void setFileName(QString fileName);
    void setErrorMessage(QString errorMessage);
    void setNullImage();
    bool startRead();
    bool continueRead(QDataStream& bmp_file_stream);

    QString m_fileName;
    QImage m_image;
    QString m_errorMessage;
    bool m_imageOpaque;
    bool m_imageTransparent;
    ImageFormat m_imageFormat;
};

#endif // S_FLIGHTSIMULATORBMPREADER_H
