#pragma once
#include <QString>
#include <vector>

// [간선(Edge) 정의] 단일 항공편 정보를 담는 구조체
struct Flight {
    QString flightNumber; // 항공편 번호 (예: "KE701")
    QString destination;  // 도착 도시 이름 (예: "도쿄")
    int price;            // 항공권 가격 (원 단위)
    QString duration;     // 비행 소요 시간 (예: "2시간 20분")
};

// [노드(Node) 정의] 하나의 도시 정보와 해당 도시에서 출발하는 항공편 리스트를 담는 구조체
struct CityNode {
    QString cityName;           // 도시 이름 (예: "서울")
    std::vector<Flight> flights; // 이 도시에서 출발하는 항공편(간선)들의 동적 배열 리스트
};