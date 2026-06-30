#include <iostream>
#include <vector>
using namespace std;

int tedadkol;
vector<int> adadasli;
void zirmajmue(int andis, vector<int> ziyadshode)
{
    for (int i = 0; i < ziyadshode.size(); i++) {
        cout << ziyadshode[i];
        if (i < ziyadshode.size() - 1) {
            cout << " ";
        }
    }
    cout << "\n";
    for (int i = andis; i < tedadkol; i++)
        {
        ziyadshode.push_back(adadasli[i]);
        zirmajmue(i + 1, ziyadshode);
        ziyadshode.pop_back();
    }
}
int main()
{
    cin.tie(NULL);

    if (!(cin >> tedadkol)) {
        return 0;
    }

    adadasli.resize(tedadkol);
    for (int i = 0; i < tedadkol; i++) {
        cin >> adadasli[i];
    }
    vector<int> shoroo_khali;
    zirmajmue(0, shoroo_khali);
    return 0;
}