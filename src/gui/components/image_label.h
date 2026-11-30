#pragma once
#include <QPixmap>
#include <QtWidgets>
/**
 * QLabel specialization that keeps the original pixmap and recomputes a smooth, aspect-
 * preserving display pixmap as the widget size changes.
 */
class ImageLabel : public QLabel
{
  public:
    using QLabel::QLabel;

    /// Replaces the source image and immediately updates the visible pixmap for the current
    /// content size.
    void setImagePixmap(const QPixmap &pixmap)
    {
        // Retain the original pixmap rather than scaling an already scaled copy on subsequent
        // resizes.
        m_image = pixmap;
        updateImage();
        // updateGeometry();
    }

  private:
    QPixmap m_image;
    /// Recalculates the rendered pixmap after Qt changes the label geometry.
    void resizeEvent(QResizeEvent *event) override
    {
        QLabel::resizeEvent(event);
        updateImage();
    }
    /// Scales only a valid source image; a null pixmap leaves the current label content
    /// untouched.
    void updateImage()
    {
        if (!m_image.isNull())
        {
            // Keep the image undistorted and use smooth filtering when fitting it into the label’s
            // content area.
            setPixmap(m_image.scaled(contentsRect().size(), Qt::KeepAspectRatio,
                                     Qt::SmoothTransformation));
        }
    }
};
