#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    const int N = 5;
    string source[N] = {"Coal", "Petroleum", "Solar", "Wind", "Biomass"};
    bool renewable[N] = {false, false, true, true, true};
    double energy[N], total = 0, renewableTotal = 0, nonRenewableTotal = 0;
    int maximumIndex = 0;

    cout << "RENEWABLE ENERGY CONSUMPTION AND EFFICIENCY ANALYSIS\n";
    cout << "Enter energy generated (kWh):\n";
    for (int i = 0; i < N; ++i) {
        do {
            cout << source[i] << ": ";
            cin >> energy[i];
            if (energy[i] < 0) cout << "Energy cannot be negative. Try again.\n";
        } while (energy[i] < 0);
        total += energy[i];
        if (renewable[i]) renewableTotal += energy[i];
        else nonRenewableTotal += energy[i];
        if (energy[i] > energy[maximumIndex]) maximumIndex = i;
    }

    cout << fixed << setprecision(2);
    cout << "\nEnergy Source       Type             Energy(kWh)    Contribution(%)\n";
    cout << "------------------------------------------------------------------\n";
    for (int i = 0; i < N; ++i) {
        double percent = total > 0 ? energy[i] * 100.0 / total : 0;
        cout << left << setw(19) << source[i]
             << setw(17) << (renewable[i] ? "Renewable" : "Non-renewable")
             << right << setw(12) << energy[i] << setw(17) << percent << "\n";
    }
    cout << "\nTotal energy: " << total << " kWh\n";
    cout << "Renewable energy: " << renewableTotal << " kWh\n";
    cout << "Non-renewable energy: " << nonRenewableTotal << " kWh\n";
    if (total > 0) {
        cout << "Renewable share: " << renewableTotal * 100.0 / total << "%\n";
        cout << "Maximum contributor: " << source[maximumIndex] << "\n";
    } else {
        cout << "No energy was entered; percentages are undefined.\n";
    }

    cout << "\nBAR GRAPH (each # represents approximately 2%):\n";
    for (int i = 0; i < N; ++i) {
        double p = total > 0 ? energy[i] * 100.0 / total : 0;
        cout << left << setw(10) << source[i] << " | ";
        for (int j = 0; j < static_cast<int>(p / 2 + 0.5); ++j) cout << '#';
        cout << " " << p << "%\n";
    }
    return 0;
}
