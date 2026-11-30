#pragma once

#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include <QElapsedTimer>
#include <QFont>
#include <QString>
#include <QTimer>
#include <vector>
#include <cstdint>
#include "sphere_test_result.h"

struct Mesh {
    std::vector<float> vertices;
    std::vector<uint32_t> indices;
};

class SphereWidget : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core {
    Q_OBJECT

public:
    explicit SphereWidget(QWidget* parent = nullptr);
    ~SphereWidget() override;

    SphereTestSummary buildTestSummary() const;

public slots:
    void setDetail(int newDetail);
    void setStressLevel(int newStress);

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
    int m_detail = 12;
    int m_stressLevel = 4;
    float m_aspect = 1.0f;
    float m_angle = 0.0f;

    // Live FPS, clock speed, and summary tracking
    QTimer m_renderTimer;
    QElapsedTimer m_testTimer;
    QElapsedTimer m_fpsTimer;
    QElapsedTimer m_frameTimer;
    int m_frameCount = 0;
    long long m_totalFrames = 0;
    double m_fps = 0.0;
    double m_clockGHz = 0.0;
    QFont m_statsFont;
    QString m_statsText;
    std::vector<double> m_fpsSamples;
    std::vector<double> m_clockSamples;

#if defined(Q_OS_WIN)
    void* m_pdhQuery = nullptr;
    void* m_pdhCounter = nullptr;
    double m_baseMaxMhz = 0.0;
#endif
};
