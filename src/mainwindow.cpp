#include "mainwindow.h"

#include <QAction>
#include <QCheckBox>
#include <QFile>
#include <QFileDialog>
#include <QGridLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QRandomGenerator>
#include <QSpinBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTextStream>
#include <QVBoxLayout>
#include <QtGlobal>

namespace {
static constexpr int kMaxRowsCols = 1000; // sanity limit
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    buildUi();
}

void MainWindow::buildUi() {
    auto* central = new QWidget(this);
    auto* rootLayout = new QVBoxLayout(central);

    // Controls row
    auto* controls = new QWidget(central);
    auto* grid = new QGridLayout(controls);

    rowsLabel_ = new QLabel("Rows:", controls);
    colsLabel_ = new QLabel("Cols:", controls);
    rowsSpin_ = new QSpinBox(controls);
    colsSpin_ = new QSpinBox(controls);
    rowsSpin_->setRange(0, kMaxRowsCols);
    colsSpin_->setRange(0, kMaxRowsCols);
    rowsSpin_->setValue(3);
    colsSpin_->setValue(4);

    randomBtn_ = new QPushButton("Random Fill", controls);
    swapBtn_ = new QPushButton("Swap Even/Odd Columns", controls);
    loadBtn_ = new QPushButton("Load...", controls);
    saveBtn_ = new QPushButton("Save...", controls);

    int col = 0;
    grid->addWidget(rowsLabel_, 0, col++);
    grid->addWidget(rowsSpin_, 0, col++);
    grid->addWidget(colsLabel_, 0, col++);
    grid->addWidget(colsSpin_, 0, col++);
    grid->addWidget(randomBtn_, 0, col++);
    grid->addWidget(swapBtn_, 0, col++);
    grid->addWidget(loadBtn_, 0, col++);
    grid->addWidget(saveBtn_, 0, col++);

    table_ = new QTableWidget(0, 0, central);
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    table_->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed | QAbstractItemView::AnyKeyPressed);

    rootLayout->addWidget(controls);
    rootLayout->addWidget(table_);

    setCentralWidget(central);
    setWindowTitle("Matrix Swap Columns (Even/Odd)");

    // Initial matrix
    resizeMatrix(rowsSpin_->value(), colsSpin_->value());
    randomFill(data_, -9, 9);
    syncUiFromData();

    // Signals
    connect(rowsSpin_, qOverload<int>(&QSpinBox::valueChanged), this, &MainWindow::onDimensionsChanged);
    connect(colsSpin_, qOverload<int>(&QSpinBox::valueChanged), this, &MainWindow::onDimensionsChanged);
    connect(randomBtn_, &QPushButton::clicked, this, &MainWindow::onRandomFill);
    connect(swapBtn_, &QPushButton::clicked, this, &MainWindow::onSwapColumns);
    connect(loadBtn_, &QPushButton::clicked, this, &MainWindow::onLoadFromFile);
    connect(saveBtn_, &QPushButton::clicked, this, &MainWindow::onSaveToFile);
    connect(table_, &QTableWidget::cellChanged, this, &MainWindow::onCellChanged);
}

void MainWindow::resizeMatrix(int rows, int cols) {
    data_.rows = rows;
    data_.cols = cols;
    data_.values.resize(rows);
    for (int r = 0; r < rows; ++r) {
        data_.values[r].resize(cols);
    }
}

void MainWindow::syncUiFromData() {
    updatingUi_ = true;
    table_->blockSignals(true);
    table_->setRowCount(data_.rows);
    table_->setColumnCount(data_.cols);

    for (int r = 0; r < data_.rows; ++r) {
        for (int c = 0; c < data_.cols; ++c) {
            auto* item = table_->item(r, c);
            if (!item) {
                item = new QTableWidgetItem();
                table_->setItem(r, c, item);
            }
            item->setText(QString::number(data_.values[r][c]));
        }
    }

    table_->blockSignals(false);
    updatingUi_ = false;
}

void MainWindow::syncDataFromUi() {
    for (int r = 0; r < data_.rows; ++r) {
        for (int c = 0; c < data_.cols; ++c) {
            QTableWidgetItem* item = table_->item(r, c);
            if (!item) continue;
            bool ok = false;
            double v = item->text().toDouble(&ok);
            if (!ok) continue; // leave previous value if invalid
            data_.values[r][c] = v;
        }
    }
}

bool MainWindow::validate(const MatrixData& m, QString& errorMessage) {
    if (m.rows < 0 || m.cols < 0) {
        errorMessage = "Negative dimensions";
        return false;
    }
    if (m.rows == 0 || m.cols == 0) {
        errorMessage = "Matrix must be non-empty";
        return false;
    }
    if (m.values.size() != m.rows) {
        errorMessage = "Row count mismatch";
        return false;
    }
    for (int r = 0; r < m.rows; ++r) {
        if (m.values[r].size() != m.cols) {
            errorMessage = QString("Column count mismatch at row %1").arg(r);
            return false;
        }
    }
    return true;
}

void MainWindow::swapEvenOddColumns(MatrixData& m) {
    // Swap columns with even/odd indices (1-based per task), starting from left.
    // In 0-based indexing: swap (0,1), (2,3), (4,5), ...
    if (m.cols < 2) return;
    for (int c = 0; c + 1 < m.cols; c += 2) {
        for (int r = 0; r < m.rows; ++r) {
            std::swap(m.values[r][c], m.values[r][c + 1]);
        }
    }
}

void MainWindow::randomFill(MatrixData& m, int minVal, int maxVal) {
    if (minVal > maxVal) std::swap(minVal, maxVal);
    for (int r = 0; r < m.rows; ++r) {
        for (int c = 0; c < m.cols; ++c) {
            int v = QRandomGenerator::global()->bounded(minVal, maxVal + 1);
            m.values[r][c] = static_cast<double>(v);
        }
    }
}

bool MainWindow::loadFromFilePath(const QString& path, MatrixData& out, QString& errorMessage) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        errorMessage = QString("Cannot open file: %1").arg(f.errorString());
        return false;
    }
    QTextStream ts(&f);
    int rows, cols;
    if (!(ts >> rows >> cols)) {
        errorMessage = "Failed to read dimensions";
        return false;
    }
    if (rows < 0 || cols < 0 || rows > kMaxRowsCols || cols > kMaxRowsCols) {
        errorMessage = "Invalid dimensions";
        return false;
    }
    MatrixData tmp;
    tmp.rows = rows;
    tmp.cols = cols;
    tmp.values = QVector<QVector<double>>(rows, QVector<double>(cols));

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            double v;
            if (!(ts >> v)) {
                errorMessage = QString("Not enough data at (%1,%2)").arg(r).arg(c);
                return false;
            }
            tmp.values[r][c] = v;
        }
    }

    out = std::move(tmp);
    return true;
}

bool MainWindow::saveToFilePath(const QString& path, const MatrixData& in, QString& errorMessage) {
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        errorMessage = QString("Cannot open file for write: %1").arg(f.errorString());
        return false;
    }
    QTextStream ts(&f);
    ts << in.rows << ' ' << in.cols << '\n';
    for (int r = 0; r < in.rows; ++r) {
        for (int c = 0; c < in.cols; ++c) {
            if (c) ts << ' ';
            ts << in.values[r][c];
        }
        ts << '\n';
    }
    return true;
}

void MainWindow::onDimensionsChanged() {
    int rows = rowsSpin_->value();
    int cols = colsSpin_->value();
    if (rows > kMaxRowsCols || cols > kMaxRowsCols) {
        QMessageBox::warning(this, "Invalid size", "Too many rows or columns");
        return;
    }
    resizeMatrix(rows, cols);
    syncUiFromData();
}

void MainWindow::onRandomFill() {
    syncDataFromUi();
    randomFill(data_, -9, 9);
    syncUiFromData();
}

void MainWindow::onSwapColumns() {
    syncDataFromUi();
    QString error;
    if (!validate(data_, error)) {
        QMessageBox::warning(this, "Validation error", error);
        return;
    }
    swapEvenOddColumns(data_);
    syncUiFromData();
}

void MainWindow::onLoadFromFile() {
    QString path = QFileDialog::getOpenFileName(this, "Load Matrix", QString(), "Text Files (*.txt);;All Files (*)");
    if (path.isEmpty()) return;
    MatrixData loaded;
    QString error;
    if (!loadFromFilePath(path, loaded, error)) {
        QMessageBox::critical(this, "Load failed", error);
        return;
    }

    data_ = loaded;
    rowsSpin_->setValue(data_.rows);
    colsSpin_->setValue(data_.cols);
    syncUiFromData();
}

void MainWindow::onSaveToFile() {
    QString path = QFileDialog::getSaveFileName(this, "Save Matrix", QString(), "Text Files (*.txt);;All Files (*)");
    if (path.isEmpty()) return;
    syncDataFromUi();
    QString error;
    if (!saveToFilePath(path, data_, error)) {
        QMessageBox::critical(this, "Save failed", error);
        return;
    }
}

void MainWindow::onCellChanged(int row, int column) {
    if (updatingUi_) return;
    QTableWidgetItem* item = table_->item(row, column);
    if (!item) return;
    bool ok = false;
    double v = item->text().toDouble(&ok);
    if (!ok) {
        // Revert to previous value
        updatingUi_ = true;
        item->setText(QString::number(data_.values[row][column]));
        updatingUi_ = false;
        return;
    }
    data_.values[row][column] = v;
}
