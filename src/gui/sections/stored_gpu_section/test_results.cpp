#include "test_results.h"
#include "qt_conversions.h"
TestResults::TestResults(Backend &backend, QWidget *parent)
    : QWidget(parent), backend(backend)
{
    BenchmarkTest benchmark{std::chrono::milliseconds{1000},
                        std::chrono::milliseconds{100}};
    setAttribute(Qt::WA_StyledBackground, true);

    auto *mainLayout = new QVBoxLayout(this);

    auto *headerLayout = new QHBoxLayout();
    auto *titleLabel = new QLabel(m_title);

    titleLabel->setObjectName("titleLabel");

    headerLayout->addWidget(titleLabel, 1, Qt::AlignTop);
    mainLayout->addLayout(headerLayout, 1);

    auto *benchmark1 = benchmarkResults(benchmark);
    auto *benchmark2 = benchmarkResults(benchmark);
    auto *benchmark3 = benchmarkResults(benchmark);
    auto *benchmark4 = benchmarkResults(benchmark);

    auto *scrollArea = new QScrollArea(this);
    auto *content = new QWidget;
    auto *contentLayout = new QVBoxLayout(content);

    contentLayout->addWidget(benchmark1);
    contentLayout->addWidget(benchmark2);
    contentLayout->addWidget(benchmark3);
    contentLayout->addWidget(benchmark4);
    contentLayout->addStretch();

    scrollArea->setWidgetResizable(true);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setWidget(content);

    mainLayout->addWidget(scrollArea, Qt::AlignTop);

    this->setStyleSheet("#titleLabel { font-size: 20px}");
}

QGroupBox *TestResults::benchmarkResults(const BenchmarkTest &benchmark)
{

    auto *benchmarkResultsBox =
        new QGroupBox(toQString(benchmark.name()), this);
    benchmarkResultsBox->setObjectName(benchmark.name());
    auto *formLayout = new QFormLayout(benchmarkResultsBox);
    QLabel *min = new QLabel("-");
    min->setObjectName("min");
    QLabel *max = new QLabel("-");
    max->setObjectName("max");
    QLabel *avg = new QLabel("-");
    avg->setObjectName("avg");
    QLabel *timing = new QLabel("-");
    timing->setObjectName("timing");
    formLayout->addRow("Minimum Value: ", min);
    formLayout->addRow("Maximum Value: ", max);
    formLayout->addRow("Average Value: ", avg);
    formLayout->addRow("Testing time: ", timing);
    formLayout->setContentsMargins(12, 20, 12, 12);
    formLayout->setVerticalSpacing(12);
    formLayout->setHorizontalSpacing(16); // píxeles
    benchmarkResultsBox->setStyleSheet(R"(
    QGroupBox {
        border: 1px solid #6dbdd5;
        border-radius: 6px;
        margin-top: 12px;
        padding: 12px 8px 8px 8px;
    }

    QGroupBox::title {
        subcontrol-origin: margin;
        left: 10px;
        padding: 0 4px;
    }
    )");

    return benchmarkResultsBox;
}

void TestResults::updateValues(const BenchmarkTest &benchmark)
{
    QGroupBox *box =
        this->findChild<QGroupBox *>(toQString(benchmark.name()));

    if (box)
    {
        if (auto *label = box->findChild<QLabel *>("min"))
            label->setText(toQString(benchmark.get_min()));

        if (auto *label = box->findChild<QLabel *>("max"))
            label->setText(toQString(benchmark.get_max()));

        if (auto *label = box->findChild<QLabel *>("avg"))
            label->setText(toQString(benchmark.get_avg()));

        if (auto *label = box->findChild<QLabel *>("timing"))
            label->setText(toQString(benchmark.get_time().count()) +
                           " ms");
    }
}
