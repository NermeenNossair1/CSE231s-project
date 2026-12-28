#include <iostream>
#include <string>
using namespace std;
bool readMatrix(string line, float ar[][100], float ai[][100], int &rows, int &cols);
void eliminate(float ar[][100], float ai[][100], float cr[][100], float ci[][100], int n, float &dr, float &di, bool flag);
void printNumber(float r, float i, bool fourDecimals);
void transpose(float ar[][100], float ai[][100], float cr[][100], float ci[][100], int rows, int cols);
bool inverse(float ar[][100], float ai[][100], float cr[][100], float ci[][100], int rows, int cols);
bool readPower(string line, int &p);
bool power(float ar[][100], float ai[][100], float cr[][100], float ci[][100], int rows, int cols, int p);
bool addSubtract(float ar[][100], float ai[][100], float br[][100], float bi[][100], float cr[][100], float ci[][100], int ra, int ca, int rb, int cb, int sign);
bool multiplication(float ar[][100], float ai[][100], float br[][100], float bi[][100], float cr[][100], float ci[][100], int ra, int ca, int rb, int cb);
bool division(float ar[][100], float ai[][100], float br[][100], float bi[][100], float cr[][100], float ci[][100], int ra, int ca, int rb, int cb);

double roundFour(double x) {
    if(x >= 1000000000 || x <= -1000000000) return x;
    int sign = 1;
    if(x < 0) { sign = -1; x = -x; }
    int whole = x; int fraction = (x - whole) * 10000 + 0.5;
    return sign * (whole + fraction / 10000.0);
}
void printValue(double x, bool fourDecimals) {
    if(x == 0) { cout << 0; return; }
    if(!fourDecimals || x >= 1000000000 || x <= -1000000000) { cout << x; return; }
    if(x < 0) { cout << "-"; x = -x; }
    int whole = x; int fraction = (x - whole) * 10000 + 0.5;
    if(fraction == 10000) { whole++; fraction = 0; }
    cout << whole;
    if(fraction > 0) {
        cout << ".";
        int place = 1000;
        while(place > 0) {
            cout << fraction / place;
            fraction = fraction % place;
            if(fraction == 0) break;
            place = place / 10;
        }
    }
}
void printNumber(float r, float im, bool fourDecimals) {
    double realPart = r; double imagPart = im;
    if(fourDecimals) { realPart = roundFour(realPart); imagPart = roundFour(imagPart); }
    if(imagPart == 0) { printValue(realPart, fourDecimals); return; }
    if(realPart != 0) { printValue(realPart, fourDecimals); if(imagPart > 0) cout << "+"; }
    if(imagPart == 1) cout << "i";
    else if(imagPart == -1) cout << "-i";
    else { printValue(imagPart, fourDecimals); cout << "i"; }
}
void printMatrix(float r[100][100], float im[100][100],
                 int rows, int cols, bool fourDecimals) {
    cout << "[";
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) { printNumber(r[i][j], im[i][j], fourDecimals); if(j < cols-1) cout << " "; }
        if(i < rows-1) cout << ";";
    }
    cout << "]";
}
void transpose(float ar[100][100], float ai[100][100],
               float cr[100][100], float ci[100][100],
               int rows, int cols) {
    for(int i = 0; i < rows; i++)
        for(int j = 0; j < cols; j++) { cr[j][i] = ar[i][j]; ci[j][i] = ai[i][j]; }
}
int main() {
    cout << "Testing roundFour:" << endl;
    cout << roundFour(0.342105) << endl;

    cout << "\nTesting printValue:" << endl;
    printValue(3.141592, true);
    cout << endl;

    cout << "\nTesting printNumber:" << endl;
    printNumber(3, 2, true);
    cout << endl;

    cout << "\nTesting printMatrix:" << endl;
    float r[100][100] = {{1, 2, 3}, {4, 5, 6}};
    float im[100][100] = {};
    printMatrix(r, im, 2, 3, false);

    cout << "\nTesting transpose:" << endl;
    float tr[100][100] = {};
    float ti[100][100] = {};
    transpose(r, im, tr, ti, 2, 3);
    printMatrix(tr, ti, 3, 2, false);

    return 0;
}
