#include "bode_diagramm.h"
#include "ui_bode_diagramm.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QtPrintSupport/QPrinter>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->pushButton_plotten, &QPushButton::clicked,
            this, &MainWindow::onPlotButtonClicked);
    connect(ui->pushButton_pdf_export, &QPushButton::clicked,
            this, &MainWindow::onPdfExportButtonClicked);


    //Amplitudendiagramm initialisieren
    amplitudeSeries = new QLineSeries();
    amplitudeChart = new QChart();
    amplitudeChart->legend()->hide();
    amplitudeChart->addSeries(amplitudeSeries);

    //logarithmische x-Achse initialisieren
    axisXAmplitude = new QLogValueAxis;
    axisXAmplitude->setTitleText("Frequenz in rad/s");
    axisXAmplitude->setLabelFormat("%g");
    axisXAmplitude->setMinorTickCount(8);
    axisXAmplitude->setRange(10e-3, 10e2);
    amplitudeChart->addAxis(axisXAmplitude, Qt::AlignBottom);
    amplitudeSeries->attachAxis(axisXAmplitude);

    //y-Achse initialisieren
    axisYAmplitude = new QValueAxis;
    axisYAmplitude->setTitleText("Betrag in dB");
    axisYAmplitude->setTickCount(8);
    axisYAmplitude->setLabelFormat("%.1f");
    amplitudeChart->addAxis(axisYAmplitude, Qt::AlignLeft);
    amplitudeSeries->attachAxis(axisYAmplitude);


    ui->widget_amplitudendiagramm->setChart(amplitudeChart);
    ui->widget_amplitudendiagramm->setRenderHint(QPainter::Antialiasing);

    //Phasendiagramm initialisieren
    phaseSeries = new QLineSeries();
    phaseChart  = new QChart();
    phaseChart->legend()->hide();
    phaseChart->addSeries(phaseSeries);

    axisXPhase = new QLogValueAxis;
    axisXPhase->setTitleText("Frequenz in rad/s");
    axisXPhase->setLabelFormat("%g");
    axisXPhase->setMinorTickCount(8);
    axisXPhase->setRange(10e-3, 10e2);

    phaseChart->addAxis(axisXPhase, Qt::AlignBottom);
    phaseSeries->attachAxis(axisXPhase);

    axisYPhase = new QValueAxis;
    axisYPhase->setTitleText("Phase in Grad");
    axisYPhase->setTickCount(8);
    axisYPhase->setLabelFormat("%.1f");
    phaseChart->addAxis(axisYPhase, Qt::AlignLeft);
    phaseSeries->attachAxis(axisYPhase);


    ui->widget_phasendiagramm->setChart(phaseChart);
    ui->widget_phasendiagramm->setRenderHint(QPainter::Antialiasing);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::readInput() {

    //Inhalt aus Eingabefeldern als string speichern
    QString zerosInput;
    QString polesInput;
    QString gainInput;
    zerosInput = ui->lineEdit_nullstellen->text();
    polesInput = ui->lineEdit_polstellen->text();
    gainInput = ui->lineEdit_verstaerkung->text();

    //Leerzeichen entfernen
    zerosInput.replace((" "), "");
    polesInput.replace((" "), "");
    gainInput.replace((" "),"");

    //Eingabe in einzelne Listenelemente auftrennen, leere Elemente aussparen
    QList <QString> zerosString;
    QList <QString> polesString;
    zerosString = zerosInput.split(',',Qt::SkipEmptyParts);
    polesString = polesInput.split(',',Qt::SkipEmptyParts);

    //String in Double überführen; Buchstaben und Sonderzeichen aussparen
    bool isValid;

    QList <double> zerosDouble;
    zeros.clear();

    for (int i = 0; i < zerosString.size(); i++) {
        zerosDouble.append(zerosString[i].toDouble(&isValid));
        if(isValid) {
            zeros.append(zerosDouble[i]);
        }
    }
    QList <double> polesDouble;
    poles.clear();

    for (int i = 0; i < polesString.size(); i++) {
        polesDouble.append(polesString[i].toDouble(&isValid));
        if(isValid) {
            poles.append(polesDouble[i]);
        }
    }

    //Eingabe Verstärkung prüfen und bearbeiten
    gain = gainInput.toDouble(&isGainValid);
    if (gainInput.contains(',')) {
        ui->label_fehlerverstaerkungseingabe->setText("Bitte Einzelwert eingeben");
    }
    else if (gainInput == "0.0" || gainInput == "0." || gainInput == "0") {
        isGainValid = false;
        ui->label_fehlerverstaerkungseingabe->setText("Bitte Verstärkung ungleich 0 eingeben");
    }
    else if (gainInput.isEmpty()) {
        isGainValid = false;
        ui->label_fehlerverstaerkungseingabe->setText("Bitte Verstärkung oder 1 eingeben");
    }
    else if (!isGainValid) {
        ui->label_fehlerverstaerkungseingabe->setText("Bitte nur Zahlen eingeben");
    }
    else {
        ui->label_fehlerverstaerkungseingabe->setText("Verstärkung: " + QString::number(gain));
    }


    //eingegebene Nullstellen im Label anzeigen
    QList <QString> zerosOutput;
    for (int i = 0; i < zeros.size(); i++) {
        zerosOutput.append(QString::number(zeros[i]));
    }
    QString zerosTotal;
    for (int i = 0; i < zerosOutput.size(); i++) {
        zerosTotal.append(zerosOutput[i] + ",");
    }
    //letztes Komma entfernen
    if (zerosTotal.endsWith(',')) {
        zerosTotal.chop(1);
    }

    if (zerosTotal.isEmpty()) {
        ui->label_fehlernullstelleneingabe->setText("Nullstellen: keine");
    }
    else {
        ui->label_fehlernullstelleneingabe->setText("Nullstellen: " + zerosTotal);
    }

    //eingegebene Polstellen im Label anzeigen
    QList <QString> polesOutput;
    for (int i = 0; i < poles.size(); i++) {
        polesOutput.append(QString::number(poles[i]));
    }
    QString polesTotal;
    for (int i = 0; i < polesOutput.size(); i++) {
        polesTotal.append(polesOutput[i] + ",");
    }
    //letztes Komma entfernen
    if (polesTotal.endsWith(',')) {
        polesTotal.chop(1);
    }

    if (polesTotal.isEmpty()) {
        ui->label_fehlerpolstelleneingabe->setText("Polstellen: keine");
    }
    else {
        ui->label_fehlerpolstelleneingabe->setText("Polstellen: " + polesTotal);
    }
}

void MainWindow::calculateResponse() {

    //Amplitudengang für versch. Frequenzen berechnen
    frequencyValues.clear();
    for (double w = 1e-2; w <= 1e3; w *= 10.0) {
        for (double s = 1.0; s < 10.0; s += 0.1) {
            double value = w * s;
            if (w > 1e3) break;
            frequencyValues.append(value);
        }
    }

    QVector <double> zeroMagnitudes;
    QVector <double> poleMagnitudes;
    QVector <double> magnitudeTotal;
    magnitudeDbValues.clear();

    for (int j = 0; j < frequencyValues.size(); j++) {
        double numeratorProduct = 1.0;
        for (int i = 0; i < zeros.size(); i++) {
            double singleMagnitude = (sqrt((zeros[i] * zeros[i]) + (frequencyValues[j] * frequencyValues[j])));
            numeratorProduct *= singleMagnitude;
        }

        double denominatorProduct = 1.0;
        for (int i = 0; i < poles.size(); i++) {
            double singlePoleMagnitude = (sqrt((poles[i] * poles[i]) + (frequencyValues[j] * frequencyValues[j])));
            denominatorProduct *= singlePoleMagnitude;
        }

        zeroMagnitudes.append(numeratorProduct);
        poleMagnitudes.append(denominatorProduct);

        double transferValue = gain * numeratorProduct/denominatorProduct;
            magnitudeTotal.append(transferValue);

        //Amplitudengang im dB-Bereich berechnen
        if (transferValue != 0.0) {
            magnitudeValueDb = 20.0 * log10(fabs(transferValue));
        }
        else {
            magnitudeValueDb = -INFINITY;
        }
        magnitudeDbValues.append(magnitudeValueDb);
    }

    //Phasengang für versch. Frequenzen berechnen
    QVector <double> zeroPhases;
    QVector <double> polePhases;
    phaseDegreeValues.clear();

    for (int i = 0; i<frequencyValues.size(); i++) {
        double zeroSum = 0.0;
        for (int m = 0; m<zeros.size(); m++) {
            double singleZeroPhase = 0.0;

            if (zeros[m] == 0.0) {
                singleZeroPhase = 90.0;
            }
            else {
                singleZeroPhase = (atan(frequencyValues[i]/(-zeros[m])))*180/M_PI;
            }
            zeroSum += singleZeroPhase;
        }

        zeroPhases.append(zeroSum);

        double poleSum = 0.0;
        for (int n = 0; n < poles.size(); n++) {
            double singlePolePhase = 0.0;

            if (fabs(poles[n]) < 1e-12) {
                singlePolePhase = 90.0;}
            else {
                singlePolePhase = atan(frequencyValues[i]/(-poles[n]))*180/M_PI;
            }
            poleSum -= singlePolePhase;
        }

        polePhases.append(poleSum);

        double totalPhase = zeroSum + poleSum;
        if (gain < 0) {
            totalPhase -= 180.0;
        }
        phaseDegreeValues.append(totalPhase);
    }

}

void MainWindow::analyzeStability() {
    phaseCrossoverText.clear();
    gainCrossoverText.clear();
    phaseMarginText.clear();
    gainMarginText.clear();
    stabilityAssessment.clear();

    //-180°-Schnittfrequenz berechnen und ausgeben
    double phaseCrossoverFrequency = 0.0;
    for (int i = 1; i < phaseDegreeValues.size() && phaseCrossoverText.isEmpty(); i++) {
        if (phaseDegreeValues[i-1] > -180.0 && phaseDegreeValues[i] <= -180.0) {
            double t = (-180.0 - phaseDegreeValues[i-1]) / (phaseDegreeValues[i] - phaseDegreeValues[i-1]);
            phaseCrossoverFrequency = frequencyValues[i-1] * pow(frequencyValues[i] / frequencyValues[i-1], t);
            phaseCrossoverText = QString::number(phaseCrossoverFrequency, 'f', 3);
            ui->label_schnittfrequenzminus180grad->setText("-180°-Schnittfrequenz bei: " + phaseCrossoverText + " rad/s");
        }
    }
    if (phaseCrossoverText.isEmpty()) {
        ui->label_schnittfrequenzminus180grad->setText("-180°-Schnittfrequenz nicht gefunden!");
    }

    //Amplitudengang und -reserve für -180°-Schnittfrequenz ermitteln und ausgeben
    if (!phaseCrossoverText.isEmpty()) {
        double numeratorProduct = 1.0;
        for (int i = 0; i<zeros.size(); i++) {
            double singleNumerator = (sqrt((zeros[i] * zeros[i]) + (phaseCrossoverFrequency * phaseCrossoverFrequency)));
            numeratorProduct *= singleNumerator;
        }
        double denominatorProduct = 1.0;
        for (int i = 0; i<poles.size(); i++) {
            double singleDenominator = (sqrt((poles[i] * poles[i]) + (phaseCrossoverFrequency * phaseCrossoverFrequency)));
            denominatorProduct *= singleDenominator;
        }

        double transferAtCrossover = (gain * numeratorProduct/denominatorProduct);
        double magnitudeAtCrossover = (20 * log10(fabs(transferAtCrossover)));


        gainMargin = -magnitudeAtCrossover;

        gainMarginText = QString::number(gainMargin);
        ui->label_amplitudenreserve->setText("Amplitudenreserve: " + gainMarginText + " dB");
    }

    //0dB-Schnittfrequenz berechnen und ausgeben
    double gainCrossoverFrequency = 0.0;

    for (int i = 1; i < magnitudeDbValues.size() && gainCrossoverText.isEmpty(); i++) {
        if (magnitudeDbValues[i-1] > 0.0 && magnitudeDbValues[i] <= 0.0) {
            double t = (0.0 - magnitudeDbValues[i-1]) / (magnitudeDbValues[i] - magnitudeDbValues[i-1]);
            gainCrossoverFrequency = frequencyValues[i-1] * pow(frequencyValues[i] / frequencyValues[i-1], t);
            gainCrossoverText = QString::number(gainCrossoverFrequency, 'f', 3);
            ui->label_0dBSchnittfrequenz->setText("0dB-Schnittfrequenz bei: " + gainCrossoverText + " rad/s");
        }
    }
    if (gainCrossoverText.isEmpty()) {
        ui->label_0dBSchnittfrequenz->setText("0dB-schnittfrequenz nicht gefunden!");
    }

    //Phasengang und -reserve für 0dB-Schnittfrequenz ermitteln und ausgeben
    if (!gainCrossoverText.isEmpty()) {
        double zeroPhaseSum = 0.0;
        for (int i = 0; i<zeros.size(); i++) {
            double singleZeroPhase = 0.0;

            if (fabs(zeros[i]) < 1e-12) {
                singleZeroPhase = M_PI / 2.0;
            }
            else {
                singleZeroPhase = atan(gainCrossoverFrequency/(-zeros[i]));
            }
            zeroPhaseSum += singleZeroPhase;
        }


        double polePhaseSum = 0.0;
        for (int i = 0; i<poles.size(); i++) {
            double singlePolePhase = 0.0;

            if (fabs(poles[i]) < 1e-12) {
                singlePolePhase = M_PI / 2.0;
            }
            else {
                singlePolePhase = atan(gainCrossoverFrequency/(-poles[i]));
            }
            polePhaseSum -= singlePolePhase;
        }

        double totalPhase = (zeroPhaseSum + polePhaseSum) * 180 / M_PI;

        if(gain < 0) {
            totalPhase -= 180.0;
        }

        phaseMargin = -totalPhase - (-180);

        phaseMarginText = QString::number(phaseMargin);
        ui->label_phasenreserve->setText("Phasenreserve: " + phaseMarginText + "°");
    }


    //Stabilitätsbewertung und Ausgabe
    if (phaseCrossoverText.isEmpty()) {
        ui->label_amplitudenreserve->setText("Amplitudenreserve nicht definiert");
    }
    if (gainCrossoverText.isEmpty()) {
        ui->label_phasenreserve->setText("Phasenreserve nicht definiert");
    }

    if ((!phaseMarginText.isEmpty() && phaseMargin > 0) && (!gainMarginText.isEmpty() && gainMargin > 0)) {
        stabilityAssessment = ("Übertragungsfunktion ist stabil!");
    }
    else if ((!phaseMarginText.isEmpty() && phaseMargin == 0) || (!gainMarginText.isEmpty() && gainMargin == 0)) {
        stabilityAssessment = ("Übertragungsfunktion ist grenzstabil!");
    }
    else if ((!phaseMarginText.isEmpty() && phaseMargin < 0) || (!gainMarginText.isEmpty() && gainMargin < 0)) {
        stabilityAssessment = ("Übertragungsfunktion ist instabil!");
    }

    ui->label_stabilitaetsbewertung->setText(stabilityAssessment);
}

void MainWindow::updateCharts(){

    //Datenpunkte Amplitudendiagramm erstellen
    amplitudeSeries->clear();

    for (int i = 0; i < frequencyValues.size() && i < magnitudeDbValues.size(); i++) {
        if (isGainValid) {
            amplitudeSeries->append(QPointF(frequencyValues[i], magnitudeDbValues[i]));
        }
    }


    //Datenpunkte Phasendiagramm erstellen
    phaseSeries->clear();


    for (int i = 0; i < frequencyValues.size() && i < phaseDegreeValues.size(); i++) {
        if (isGainValid) {
            phaseSeries->append(QPointF(frequencyValues[i], phaseDegreeValues[i]));
        }
    }

    //y-Achsen an die Daten anpassen
    double minAmp = magnitudeDbValues[0];
    double maxAmp = magnitudeDbValues[0];
    for (int i = 0; i < magnitudeDbValues.size(); i++) {
        double value = magnitudeDbValues[i];
        if (value < minAmp) minAmp = value;
        if (value > maxAmp) maxAmp = value;
    }
    axisYAmplitude->setRange(minAmp - 5, maxAmp + 5);

    double minPhase = phaseDegreeValues[0];
    double maxPhase = phaseDegreeValues[0];
    for (int i = 0; i < phaseDegreeValues.size(); i++) {
        double value2 = phaseDegreeValues[i];
        if (value2 < minPhase) minPhase = value2;
        if (value2 > maxPhase) maxPhase = value2;
    }
    axisYPhase->setRange(minPhase - 5, maxPhase + 5);
}

void MainWindow::exportPdf() {

    ui->label_pdf_export->clear();
    QString fileName = QFileDialog::getSaveFileName(this, "PDF speichern", "C:/BodeDiagramm.pdf", "PDF Dateien (*.pdf)");
    QMessageBox::information(this, "Gespeichert als...",fileName);

    //Rückmeldung zum Speicherprozess
    ui->label_pdf_export->setText("Bode-Diagramm\ngespeichert");

    //Erstellen eines neuen QPrinter-Objekts, das in PDF-Datei schreibt
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageOrientation(QPageLayout::Landscape);

    //Painter-Objekt malt auf das PDF
    QPainter painter1(&printer);
    if (!painter1.isActive())
        return;
    painter1.setPen(Qt::black);

    //Position und Größe der Diagramme im PDF festlegen
    QRect rectangle1 = QRect(100, 500, 10000, 10000);
    QRect rectangle2 = QRect(100, 5500, 10000, 10000);

    //Diagramme werden mit Painter in vorgegebene Rechtecke gemalt
    ui->widget_amplitudendiagramm->render(&painter1, rectangle1);
    ui->widget_phasendiagramm->render(&painter1, rectangle2);


    //Beschriftung PDF
    QFont font ("Verdana", 18);
    font.setBold(true);
    painter1.setFont(font);
    painter1.drawText(5000,500,"Bode-Diagramm");

    QFont font2 = painter1.font();
    font2.setBold(false);
    font2.setPointSize(9);
    painter1.setFont(font2);
    painter1.drawText(10000,1200,"Verstärkung: " + QString::number(gain));

    QString zerosText;
    for (int i = 0; i < zeros.size(); i++) {
        zerosText += QString::number(zeros[i]);
        if (i < zeros.size() - 1) {
            zerosText += ",";
        }
    }

    painter1.drawText(10000,1500,"Nullstellen: " + zerosText);

    QString polesText;
    for (int i = 0; i < poles.size(); i++) {
        polesText += QString::number(poles[i]);
        if (i < poles.size() - 1) {
            polesText += ",";
        }
    }

    painter1.drawText(10000,1800,"Polstellen: " + polesText);

    if (!gainCrossoverText.isEmpty()) {
        painter1.drawText(10000,2400,"Schnittfrequenz bei 0dB: " + gainCrossoverText + " rad/s");
    }

    if (!phaseCrossoverText.isEmpty()) {
        painter1.drawText(10000,2700,"Schnittfrequenz bei -180Grad: " + phaseCrossoverText + " rad/s");
    }

    if (!phaseMarginText.isEmpty()) {
        painter1.drawText(10000,3000,"Phasenreserve: " + phaseMarginText + " °");
    }

    if (!gainMarginText.isEmpty()) {
        painter1.drawText(10000,3300,"Amplitudenreserve: " + gainMarginText + " dB");
    }

    painter1.drawText(10000, 3900, stabilityAssessment);

    painter1.end();
}

void MainWindow::onPlotButtonClicked()
{
    readInput();
    calculateResponse();
    analyzeStability();
    updateCharts();
}

void MainWindow::onPdfExportButtonClicked()
{
    exportPdf();
}
