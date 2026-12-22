#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
using namespace std;

string aqiCategory(double aqi) {
    if (aqi <= 50) return "Good";
    if (aqi <= 100) return "Satisfactory";
    if (aqi <= 200) return "Moderate";
    if (aqi <= 300) return "Poor";
    if (aqi <= 400) return "Very Poor";
    return "Severe";
}

int main() {
    double aqi, ph, turbidity, dissolvedOxygen, noise;
    double maxTurbidity, minDO, noiseLimit;
    cout << "ENVIRONMENTAL POLLUTION MONITORING AND ANALYSIS\n";
    cout << "Enter AQI (0-500): "; cin >> aqi;
    cout << "Enter water pH: "; cin >> ph;
    cout << "Enter turbidity: "; cin >> turbidity;
    cout << "Enter dissolved oxygen (mg/L): "; cin >> dissolvedOxygen;
    cout << "Enter noise level (dB): "; cin >> noise;
    cout << "Enter permissible turbidity limit (same unit as input): "; cin >> maxTurbidity;
    cout << "Enter minimum acceptable dissolved oxygen (mg/L): "; cin >> minDO;
    cout << "Enter permissible noise limit (dB): "; cin >> noiseLimit;

    if (aqi < 0 || aqi > 500 || ph < 0 || ph > 14 || turbidity < 0 ||
        dissolvedOxygen < 0 || noise < 0 || maxTurbidity <= 0 || minDO <= 0 || noiseLimit <= 0) {
        cout << "Invalid input or threshold. Please enter physically meaningful values.\n";
        return 1;
    }

    cout << fixed << setprecision(2);
    cout << "\nPOLLUTION ANALYSIS REPORT\n";
    cout << "AQI category: " << aqiCategory(aqi) << "\n";
    cout << "Water pH: " << ph << (ph >= 6.5 && ph <= 8.5 ? " (within 6.5-8.5)\n" : " (outside 6.5-8.5)\n");
    cout << "Turbidity: " << turbidity << (turbidity <= maxTurbidity ? " (within entered limit)\n" : " (above entered limit)\n");
    cout << "Dissolved oxygen: " << dissolvedOxygen << (dissolvedOxygen >= minDO ? " (meets entered minimum)\n" : " (below entered minimum)\n");
    cout << "Noise: " << noise << (noise <= noiseLimit ? " dB (within entered limit)\n" : " dB (above entered limit)\n");

    // Dimensionless exceedance scores allow a transparent comparison against entered limits.
    double airScore = aqi / 100.0;
    double phScore = (ph < 6.5) ? (6.5 - ph) / 6.5 :
                     (ph > 8.5) ? (ph - 8.5) / 5.5 : 0.0;
    double turbidityScore = max(0.0, turbidity / maxTurbidity - 1.0);
    double doScore = max(0.0, minDO / dissolvedOxygen - 1.0);
    double noiseScore = max(0.0, noise / noiseLimit - 1.0);
    double scores[5] = {airScore, phScore, turbidityScore, doScore, noiseScore};
    string names[5] = {"Air (AQI index)", "Water pH deviation", "Water turbidity", "Dissolved oxygen deficit", "Noise"};
    int worst = 0;
    for (int i = 1; i < 5; ++i) if (scores[i] > scores[worst]) worst = i;
    cout << "\nRelative indicator scores (screening aid, not a regulatory ranking):\n";
    for (int i = 0; i < 5; ++i) {
        cout << left << setw(25) << names[i] << " ";
        int bars = min(40, static_cast<int>(scores[i] * 10 + 0.5));
        for (int j = 0; j < bars; ++j) cout << '#';
        cout << " " << scores[i] << "\n";
    }
    cout << "\nHighest relative indicator: " << names[worst] << "\n";
    cout << "\nCONTROL MEASURES\n";
    cout << "- Air: use cleaner fuels, public transport, emission controls and green belts.\n";
    cout << "- Water: treat wastewater, control runoff and monitor pH, turbidity and dissolved oxygen.\n";
    cout << "- Noise: maintain silencers, restrict unnecessary honking and use noise barriers.\n";
    cout << "\nNote: AQI bands follow India's commonly used 0-500 category scale. Water and noise\n"
         << "thresholds other than pH are entered by the user; local standards may differ.\n";
    return 0;
}
