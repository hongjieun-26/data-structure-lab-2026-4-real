#pragma once
#include <QMainWindow>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <map>
#include "Flight.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() = default;

private slots:
    void onCityClicked(QListWidgetItem *item);
    void onBookFlightClicked();

private:
    void initGraphData();
    void setupUI();

    // 그래프 데이터
    std::map<QString, CityNode> flightGraph;

    // UI 컴포넌트
    QListWidget *cityListWidget;
    QListWidget *flightListWidget;
    QPushButton *bookButton;
};