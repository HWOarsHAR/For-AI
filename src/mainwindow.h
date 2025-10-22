#pragma once

#include <QMainWindow>
#include <QVector>

class QLabel;
class QSpinBox;
class QPushButton;
class QTableWidget;
class QCheckBox;

struct MatrixData {
    int rows = 0;
    int cols = 0;
    QVector<QVector<double>> values; // rows x cols
};

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onDimensionsChanged();
    void onRandomFill();
    void onSwapColumns();
    void onLoadFromFile();
    void onSaveToFile();
    void onCellChanged(int row, int column);

private:
    // UI elements
    QLabel* rowsLabel_ = nullptr;
    QLabel* colsLabel_ = nullptr;
    QSpinBox* rowsSpin_ = nullptr;
    QSpinBox* colsSpin_ = nullptr;
    QPushButton* randomBtn_ = nullptr;
    QPushButton* swapBtn_ = nullptr;
    QPushButton* loadBtn_ = nullptr;
    QPushButton* saveBtn_ = nullptr;
    QTableWidget* table_ = nullptr;

    // Data
    MatrixData data_;
    bool updatingUi_ = false; // prevent signal loops when programmatically editing cells

    // Helpers
    void buildUi();
    void resizeMatrix(int rows, int cols);
    void syncUiFromData();
    void syncDataFromUi();

    // Operations
    static bool validate(const MatrixData& m, QString& errorMessage);
    static void swapEvenOddColumns(MatrixData& m);
    static void randomFill(MatrixData& m, int minVal, int maxVal);
    static bool loadFromFilePath(const QString& path, MatrixData& out, QString& errorMessage);
    static bool saveToFilePath(const QString& path, const MatrixData& in, QString& errorMessage);
};
