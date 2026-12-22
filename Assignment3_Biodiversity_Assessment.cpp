#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <limits>
using namespace std;

struct Species {
    string name, group, category;
    int population;
};

int main() {
    int n;
    cout << "BIODIVERSITY ASSESSMENT AND CONSERVATION ANALYSIS\n";
    cout << "Enter number of species: ";
    cin >> n;
    if (n <= 0 || n > 100) {
        cout << "Enter a number from 1 to 100.\n";
        return 1;
    }
    vector<Species> data(n);
    int totalPopulation = 0, endangered = 0, lowest = 0;
    for (int i = 0; i < n; ++i) {
        cout << "\nSpecies " << i + 1 << " name (use underscores instead of spaces): ";
        cin >> data[i].name;
        cout << "Group (Plant/Animal): ";
        cin >> data[i].group;
        cout << "Population count: ";
        cin >> data[i].population;
        if (data[i].population < 0) {
            cout << "Population cannot be negative.\n";
            return 1;
        }
        cout << "Category (Common/Endangered/Endemic): ";
        cin >> data[i].category;
        totalPopulation += data[i].population;
        if (data[i].category == "Endangered" || data[i].category == "endangered") ++endangered;
        if (data[i].population < data[lowest].population || i == 0) lowest = i;
    }

    cout << "\nBIODIVERSITY REPORT\n";
    cout << left << setw(20) << "Species" << setw(12) << "Group"
         << setw(14) << "Population" << "Category\n";
    cout << string(62, '-') << "\n";
    for (const auto& s : data)
        cout << left << setw(20) << s.name << setw(12) << s.group
             << setw(14) << s.population << s.category << "\n";

    cout << "\nTotal species: " << n << "\n";
    cout << "Total population: " << totalPopulation << "\n";
    cout << "Species with lowest population: " << data[lowest].name
         << " (" << data[lowest].population << ")\n";
    cout << fixed << setprecision(2)
         << "Percentage of endangered species: " << endangered * 100.0 / n << "%\n";

    cout << "\nCONSERVATION SUGGESTIONS\n";
    if (endangered > 0)
        cout << "- Protect and restore habitats; monitor endangered species regularly.\n";
    else
        cout << "- Continue habitat protection and periodic biodiversity surveys.\n";
    cout << "- Prevent poaching, illegal trade and unnecessary habitat disturbance.\n";
    cout << "- Promote native-plant restoration and community awareness.\n";
    cout << "- Protect endemic species by conserving their natural habitats.\n";
    return 0;
}
