#include "SphereWidget.h"
#include <QSurfaceFormat>
#include <QVector4D>
#include <QPainter>
#include <QFont>
#include <cmath>
#include <map>
#include <tuple>

#if defined(Q_OS_WIN)
#include <windows.h>
#include <powerbase.h>
#pragma comment(lib, "PowrProf.lib")
struct PROCESSOR_POWER_INFORMATION {
    ULONG Number;
    ULONG MaxMhz;
    ULONG CurrentMhz;
    ULONG MhzLimit;
    ULONG MaxIdleState;
    ULONG CurrentIdleState;
};
#elif defined(Q_OS_LINUX)
#include <QFile>
#include <QTextStream>
#elif defined(Q_OS_MACOS)
#include <sys/sysctl.h>
#endif

static Mesh createIcosphere(int subdivisions) {
    if (subdivisions < 1) subdivisions = 1;
    Mesh mesh;
    const float t = (1.0f + std::sqrt(5.0f)) / 2.0f;

    // 1. Base 12 vertices of an icosahedron
    const float baseVerts[12][3] = {
        {-1,  t,  0}, { 1,  t,  0}, {-1, -t,  0}, { 1, -t,  0},
        { 0, -1,  t}, { 0,  1,  t}, { 0, -1, -t}, { 0,  1, -t},
        { t,  0, -1}, { t,  0,  1}, {-t,  0, -1}, {-t,  0,  1}
    };

    // 2. Base 20 triangles
    const uint32_t baseTris[20][3] = {
        {0, 11, 5}, {0, 5, 1},  {0, 1, 7},  {0, 7, 10}, {0, 10, 11},
        {1, 5, 9},  {5, 11, 4}, {11, 10, 2},{10, 7, 6}, {7, 1, 8},
        {3, 9, 4},  {3, 4, 2},  {3, 2, 6},  {3, 6, 8},  {3, 8, 9},
        {4, 9, 5},  {2, 4, 11}, {6, 2, 10}, {8, 6, 7},  {9, 8, 1}
    };

    std::map<std::tuple<int, int, int>, uint32_t> vertexCache;

    auto getOrAddVertex = [&](float x, float y, float z) -> uint32_t {
        float len = std::sqrt(x * x + y * y + z * z);
        x /= len; y /= len; z /= len;

        auto key = std::make_tuple(
            static_cast<int>(std::round(x * 100000.0f)),
            static_cast<int>(std::round(y * 100000.0f)),
            static_cast<int>(std::round(z * 100000.0f))
        );

        auto it = vertexCache.find(key);
        if (it != vertexCache.end()) return it->second;

        uint32_t idx = static_cast<uint32_t>(mesh.vertices.size() / 3);
        mesh.vertices.insert(mesh.vertices.end(), {x, y, z});
        return vertexCache[key] = idx;
    };

    // 3. Subdivide each of the 20 faces into an N x N triangular grid
    for (int f = 0; f < 20; ++f) {
        const float* v0 = baseVerts[baseTris[f][0]];
        const float* v1 = baseVerts[baseTris[f][1]];
        const float* v2 = baseVerts[baseTris[f][2]];

        std::vector<std::vector<uint32_t>> grid(subdivisions + 1);
        for (int i = 0; i <= subdivisions; ++i) {
            grid[i].resize(subdivisions - i + 1);
            for (int j = 0; j <= subdivisions - i; ++j) {
                int k = subdivisions - i - j;
                float w0 = static_cast<float>(k) / subdivisions;
                float w1 = static_cast<float>(i) / subdivisions;
                float w2 = static_cast<float>(j) / subdivisions;

                float x = w0 * v0[0] + w1 * v1[0] + w2 * v2[0];
                float y = w0 * v0[1] + w1 * v1[1] + w2 * v2[1];
                float z = w0 * v0[2] + w1 * v1[2] + w2 * v2[2];

                grid[i][j] = getOrAddVertex(x, y, z);
            }
        }

        for (int i = 0; i < subdivisions; ++i) {
            for (int j = 0; j < subdivisions - i; ++j) {
                mesh.indices.push_back(grid[i][j]);
                mesh.indices.push_back(grid[i + 1][j]);
                mesh.indices.push_back(grid[i][j + 1]);

                if (i + j < subdivisions - 1) {
                    mesh.indices.push_back(grid[i + 1][j]);
                    mesh.indices.push_back(grid[i + 1][j + 1]);
                    mesh.indices.push_back(grid[i][j + 1]);
                }
            }
        }
    }

    return mesh;
}

SphereWidget::SphereWidget(QWidget* parent) : QOpenGLWidget(parent) {
    QSurfaceFormat fmt = format();
    fmt.setVersion(3, 3);
    fmt.setProfile(QSurfaceFormat::CoreProfile);
    fmt.setAlphaBufferSize(8);
    setFormat(fmt);

    setAttribute(Qt::WA_TranslucentBackground);
    setMinimumSize(200, 200);

    m_fpsTimer.start();
    m_clockGHz = getCpuClockGHz();
    connect(&m_renderTimer, &QTimer::timeout, this, QOverload<>::of(&SphereWidget::update));
    m_renderTimer.start(0);
}

SphereWidget::~SphereWidget() {
    m_renderTimer.stop();
    if (!isValid() || !m_vao) return;
    makeCurrent();
    glDeleteVertexArrays(1, &m_vao);
    glDeleteBuffers(1, &m_vbo);
    glDeleteBuffers(1, &m_ebo);
    doneCurrent();
}

void SphereWidget::setDetail(int newDetail) {
    if (newDetail == m_detail) return;
    m_detail = newDetail;

    if (!isValid() || !m_vbo || !m_ebo) return;
    makeCurrent();
    rebuildMesh();
    doneCurrent();

    update();
}

void SphereWidget::initializeGL() {
    if (!initializeOpenGLFunctions()) return;

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    m_program.addShaderFromSourceCode(QOpenGLShader::Vertex,
        "#version 330 core\n"
        "layout(location = 0) in vec3 aPos;\n"
        "uniform float uAspect;\n"
        "uniform float uAngle;\n"
        "out vec3 vNormal;\n"
        "void main() {\n"
        "    float c = cos(uAngle);\n"
        "    float s = sin(uAngle);\n"
        "    vec3 rotY = vec3(aPos.x * c + aPos.z * s, aPos.y, -aPos.x * s + aPos.z * c);\n"
        "    float ct = cos(0.35);\n"
        "    float st = sin(0.35);\n"
        "    vec3 rotated = vec3(rotY.x, rotY.y * ct - rotY.z * st, rotY.y * st + rotY.z * ct);\n"
        "    vNormal = rotated;\n"
        "    vec3 p = rotated * 0.7;\n"
        "    if (uAspect >= 1.0) p.x /= uAspect; else p.y *= uAspect;\n"
        "    gl_Position = vec4(p, 1.0);\n"
        "}");
    m_program.addShaderFromSourceCode(QOpenGLShader::Fragment,
        "#version 330 core\n"
        "in vec3 vNormal;\n"
        "uniform vec4 uColor;\n"
        "uniform int uLit;\n"
        "out vec4 FragColor;\n"
        "void main() {\n"
        "    if (uLit == 0) { FragColor = uColor; return; }\n"
        "    vec3 n = normalize(vNormal);\n"
        "    vec3 lightDir = normalize(vec3(0.5, 0.7, 1.0));\n"
        "    float diff = max(dot(n, lightDir), 0.0);\n"
        "    vec3 color = uColor.rgb * (0.25 + 0.75 * diff);\n"
        "    FragColor = vec4(color, uColor.a);\n"
        "}");
    if (!m_program.link()) return;

    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);

    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    rebuildMesh();
}

void SphereWidget::resizeGL(int w, int h) {
    m_aspect = (h > 0) ? static_cast<float>(w) / static_cast<float>(h) : 1.0f;
}

void SphereWidget::paintGL() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (m_indexCount > 0 && m_program.isLinked()) {
        m_program.bind();
        m_program.setUniformValue("uAspect", m_aspect);

        m_angle += 0.005f;
        if (m_angle > 6.2831853f) m_angle -= 6.2831853f;
        m_program.setUniformValue("uAngle", m_angle);

        glBindVertexArray(m_vao);

        // Shaded sphere fill
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        m_program.setUniformValue("uColor", QVector4D(0.2f, 0.6f, 1.0f, 1.0f));
        m_program.setUniformValue("uLit", 1);
        glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);

        // Wireframe overlay
        glEnable(GL_POLYGON_OFFSET_LINE);
        glPolygonOffset(-1.0f, -1.0f);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        m_program.setUniformValue("uColor", QVector4D(0.85f, 0.95f, 1.0f, 0.6f));
        m_program.setUniformValue("uLit", 0);
        glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glDisable(GL_POLYGON_OFFSET_LINE);

        glBindVertexArray(0);
        m_program.release();
    }

    // Update FPS and CPU clock every 500ms
    m_frameCount++;
    qint64 elapsed = m_fpsTimer.elapsed();
    if (elapsed >= 500) {
        m_fps = (m_frameCount * 1000.0) / elapsed;
        m_clockGHz = getCpuClockGHz();
        m_frameCount = 0;
        m_fpsTimer.restart();
    }

    // Draw live FPS and clock speed at top-left
    QPainter painter(this);
    painter.setRenderHint(QPainter::TextAntialiasing);
    painter.setFont(QFont("Monospace", 10, QFont::Bold));

    QString stats = QString("FPS: %1\nClock: %2 GHz")
                        .arg(m_fps, 0, 'f', 1)
                        .arg(m_clockGHz, 0, 'f', 2);

    QRect textRect(10, 10, 160, 44);
    painter.fillRect(textRect, QColor(0, 0, 0, 120));
    painter.setPen(Qt::white);
    painter.drawText(textRect.adjusted(8, 4, -8, -4), Qt::AlignLeft | Qt::AlignVCenter, stats);
    painter.end();
}

void SphereWidget::rebuildMesh() {
    Mesh m = createIcosphere(m_detail);
    m_indexCount = static_cast<GLsizei>(m.indices.size());

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, m.vertices.size() * sizeof(float), m.vertices.data(), GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, m.indices.size() * sizeof(uint32_t), m.indices.data(), GL_DYNAMIC_DRAW);
}

double SphereWidget::getCpuClockGHz() const {
#if defined(Q_OS_WIN)
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    std::vector<PROCESSOR_POWER_INFORMATION> ppi(sysInfo.dwNumberOfProcessors);
    if (CallNtPowerInformation(ProcessorInformation, nullptr, 0, ppi.data(),
                               static_cast<ULONG>(ppi.size() * sizeof(PROCESSOR_POWER_INFORMATION))) == 0) {
        return ppi[0].CurrentMhz / 1000.0;
    }
#elif defined(Q_OS_LINUX)
    QFile file("/proc/cpuinfo");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QString line;
        while (in.readLineInto(&line)) {
            if (line.startsWith("cpu MHz")) {
                double mhz = line.section(':', 1, 1).trimmed().toDouble();
                return mhz / 1000.0;
            }
        }
    }
#elif defined(Q_OS_MACOS)
    uint64_t freq = 0;
    size_t size = sizeof(freq);
    if (sysctlbyname("hw.cpufrequency", &freq, &size, nullptr, 0) == 0 && freq > 0) {
        return static_cast<double>(freq) / 1e9;
    }
#endif
    return 0.0;
}
