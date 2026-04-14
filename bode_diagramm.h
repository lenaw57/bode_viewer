#ifndef BODE_DIAGRAMM_H
#define BODE_DIAGRAMM_H

#include <QMainWindow>
#include <QList>
#include <QString>

#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QLogValueAxis>
#include <QtCharts/QValueAxis>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onPlotButtonClicked();
    void onPdfExportButtonClicked();

private:
    void readInput();
    void calculateResponse();
    void analyzeStability();
    void updateCharts();
    void exportPdf();

    Ui::MainWindow *ui = nullptr;

    QList<double> zeros;
    QList<double> poles;
    bool isGainValid = false;
    double gain = 0.0;

    QList<double> magnitudeDbValues;
    QList<double> phaseDegreeValues;
    QList<double> frequencyValues;

    QString phaseCrossoverText;
    QString gainMarginText;
    QString gainCrossoverText;
    QString phaseMarginText;
    QString stabilityAssessment;

    double phaseMargin = 0.0;
    double gainMargin = 0.0;
    double magnitudeValueDb = 0.0;

    QLineSeries *amplitudeSeries = nullptr;
    QChart *amplitudeChart = nullptr;

    QLineSeries *phaseSeries = nullptr;
    QChart *phaseChart = nullptr;

    QValueAxis *axisYAmplitude = nullptr;
    QValueAxis *axisYPhase = nullptr;

    QLogValueAxis *axisXAmplitude = nullptr;
    QLogValueAxis *axisXPhase = nullptr;
};

#endif // BODE_DIAGRAMM_H
