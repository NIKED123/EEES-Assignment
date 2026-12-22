#include <iostream>
#include <iomanip>
#include <algorithm>
using namespace std;

int main() {
    double area, rainfall, efficiency, people, dailyUse;
    cout << "RAINWATER HARVESTING AND WATER CONSERVATION CALCULATOR\n";
    cout << "Enter rooftop area (m^2): "; cin >> area;
    cout << "Enter annual rainfall (mm): "; cin >> rainfall;
    cout << "Enter collection efficiency (%) (0-100): "; cin >> efficiency;
    cout << "Enter number of people: "; cin >> people;
    cout << "Enter daily water consumption per person (litres): "; cin >> dailyUse;

    if (area < 0 || rainfall < 0 || efficiency < 0 || efficiency > 100 ||
        people < 0 || dailyUse < 0) {
        cout << "Invalid input. Values must be non-negative and efficiency must be 0-100.\n";
        return 1;
    }

    double V = area * rainfall * (efficiency / 100.0) / 1000.0;
    double annualDemandM3 = people * dailyUse * 365.0 / 1000.0;
    double coverage = annualDemandM3 > 0 ? min(100.0, V * 100.0 / annualDemandM3) : 0.0;

    cout << fixed << setprecision(2);
    cout << "\nRESULTS\n";
    cout << "Potential rainwater harvested: " << V << " m^3/year\n";
    cout << "Annual water demand: " << annualDemandM3 << " m^3/year\n";
    cout << "Demand met by harvesting: " << coverage << "%\n";
    cout << "Estimated annual water saved: " << min(V, annualDemandM3) << " m^3\n";
    cout << "\nWATER CONSERVATION MEASURES\n";
    cout << "- Install rooftop gutters, filters and a properly sized storage tank.\n";
    cout << "- Direct overflow to a recharge pit where suitable and permitted.\n";
    cout << "- Repair leaks and use water-efficient fixtures.\n";
    cout << "- Reuse suitable greywater for gardening and cleaning.\n";
    cout << "- Clean roofs, gutters and filters before the rainy season.\n";
    return 0;
}
