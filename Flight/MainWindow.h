#pragma once
#include <QMainWindow>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <map>
#include "Flight.h"

// ====================================================================
// MainWindow 클래스 선언 (오리지널 std::map 기반 시스템)
// ====================================================================
class MainWindow : public QMainWindow {
    Q_OBJECT // Qt 프레임워크의 시그널-슬롯(이벤트 시스템) 처리를 위한 필수 매크로

public:
    // 생성자: 부모 위젯을 인자로 받으며, 기본값은 최상위 창(nullptr)입니다.
    MainWindow(QWidget *parent = nullptr);
    // 소멸자: 기본 소멸자를 사용하도록 선언합니다.
    ~MainWindow() = default;

private slots:
    // --- Qt 슬롯(Slot) 함수: 위젯의 이벤트(시그널) 발생 시 호출되는 핸들러 ---
    // 1. 왼쪽 출발 도시 목록에서 특정 도시를 마우스로 클릭했을 때 호출되는 함수
    void onCityClicked(QListWidgetItem *item);
    // 2. 오른쪽 하단의 '예매하기' 버튼을 클릭했을 때 호출되는 함수
    void onBookFlightClicked();

private:
    // --- 내부 초기화 및 UI 구성 함수 ---
    void initGraphData(); // 고정된 항공권 그래프 데이터를 메모리에 생성하는 함수
    void setupUI();       // GUI 위젯의 배치, 레이아웃 및 이벤트 연동을 담당하는 함수

    // --- 자료구조 정의 (인접 리스트 기반 그래프 구조) ---
    // Key: 출발 도시 이름(QString) / Value: 해당 도시 정보 및 항공편 간선 리스트(CityNode)
    // std::map 구조를 활용하여 특정 출발 도시 데이터를 O(log N)의 성능으로 빠르게 검색합니다.
    std::map<QString, CityNode> flightGraph;

    // --- GUI 컴포넌트 변수 (포인터 객체) ---
    QListWidget *cityListWidget;   // 왼쪽 영역: 출발 도시 목록(노드 리스트)을 표시하는 위젯
    QListWidget *flightListWidget; // 오른쪽 영역: 선택된 도시의 운항 항공편(간선 리스트)을 표시하는 위젯
    QPushButton *bookButton;       // 오른쪽 하단: 선택한 항공편의 예매를 실행하는 버튼
};