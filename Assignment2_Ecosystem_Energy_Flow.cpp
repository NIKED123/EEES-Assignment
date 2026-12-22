#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

void analyse(const string& ecosystem, double producerEnergy) {
    string level[4] = {"Producers", "Primary consumers", "Secondary consumers", "Tertiary consumers"};
    double energy[4], lost[4];
    energy[0] = producerEnergy;
    for (int i = 1; i < 4; ++i) energy[i] = energy[i - 1] * 0.10;
    for (int i = 0; i < 3; ++i) lost[i] = energy[i] - energy[i + 1];
    lost[3] = 0;

    cout << "\n" << ecosystem << " ecosystem\n";
    cout << left << setw(23) << "Trophic level" << right << setw(17) << "Energy" << setw(17) << "Transferred/lost\n";
    cout << string(57, '-') << "\n";
    for (int i = 0; i < 4; ++i) {
        cout << left << setw(23) << level[i] << right << setw(17) << energy[i];
        if (i < 3) cout << setw(17) << (energy[i + 1]);
        else cout << setw(17) << 0.0;
        cout << "\n";
        cout << "  Energy lost after this level: " << lost[i] << "\n";
    }
    cout << "ENERGY BAR (each * represents " << (producerEnergy / 50.0) << " units approximately)\n";
    for (int i = 0; i < 4; ++i) {
        cout << left << setw(23) << level[i] << " ";
        int bars = producerEnergy > 0 ? static_cast<int>(energy[i] / producerEnergy * 50 + 0.5) : 0;
        for (int j = 0; j < bars; ++j) cout << '*';
        cout << " " << energy[i] << "\n";
    }
}

int main() {
    double forest, grassland;
    cout << "ECOSYSTEM ANALYSIS - FOOD CHAIN AND ENERGY FLOW\n";
    cout << "Enter initial producer energy for forest ecosystem: ";
    cin >> forest;
    cout << "Enter initial producer energy for grassland ecosystem: ";
    cin >> grassland;
    if (forest < 0 || grassland < 0) {
        cout << "Energy values cannot be negative.\n";
        return 1;
    }
    cout << fixed << setprecision(2);
    analyse("Forest", forest);
    analyse("Grassland", grassland);
    cout << "\nConclusion: Only 10% of energy is transferred to each successive trophic level;\n"
         << "the remaining 90% is treated as energy lost at that transfer.\n";
    return 0;
}
