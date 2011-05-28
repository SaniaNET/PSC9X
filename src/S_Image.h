#ifndef S_IMAGE_H
#define S_IMAGE_H

#include <QObject>
#include <QImage>
#include "S_Util.h"

class S_Image : public QObject
{
    Q_OBJECT
public:
    explicit S_Image(QObject *parent = 0);
    ~S_Image();
    S_Image(QImage image, bool imageIsOpaque, bool imageIsTransparent, QObject *parent = 0);
    S_Image(QImage image, bool imageIsOpaque, bool imageIsTransparent, int imageSizeMultiplicity, QObject *parent = 0);
    explicit S_Image(bool imageIsSaved);

    bool isNull();
    const QImage getImage() const;
    const bool isImageOpaque() const;
    const bool isImageTransparent() const;
    const bool isImageSizeMultiple() const;
    const int getImageSizeMultiplicity() const;
    const bool isImageSaved() const;
    const S_IntVector getSeasonMonths() const;
    void setSeasonMonths(const S_IntVector& seasonMonths);
    QImage* getImagePointer();

    S_Image(const S_Image&);
    S_Image& operator=(const S_Image&);

private:
    QImage m_image;
    bool m_imageIsOpaque;
    bool m_imageIsTransparent;
    bool m_imageSizeIsMultiple; // 256
    int m_imageSizeMultiplicity;
    bool m_imageIsSaved;
    S_IntVector m_seasonMonths;

    void setNullData();
    void setImageSizeIsNotMultiple();
    void copyImageData(const S_Image&);

signals:

public slots:

};

#endif // S_IMAGE_H
