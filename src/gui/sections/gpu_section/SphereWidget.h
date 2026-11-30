#pragma once

#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include <QElapsedTimer>
#include <QTimer>
#include <vector>
#include <cstdint>

struct Mesh {
    std::vector<float> vertices;
    std::vector<uint32_t> indices;
};

class SphereWidget : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core {
    Q_OBJECT

public:
    explicit SphereWidget(QWidget* parent = nullptr);
    ~SphereWidget() override;

public slots:
    void setDetail(int newDetail);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

private:
    void rebuildMesh();
    double getCpuClockGHz() const;

    QOpenGLShaderProgram m_program;
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ebo = 0;
    GLsizei m_indexCount = 0;
    int m_detail = 4;
    float m_aspect = 1.0f;
    float m_angle = 0.0f;


    // Live FPS & Clock Speed tracking
    QTimer m_renderTimer;
    QElapsedTimer m_fpsTimer;
    int m_frameCount = 0;
    double m_fps = 0.0;
    double m_clockGHz = 0.0;
};
