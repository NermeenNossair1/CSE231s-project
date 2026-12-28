#include <iostream>
#include <string>
#include <cmath>
using namespace std;
// Every matrix uses two 2D arrays: one for real parts and one
// for imaginary parts. Real numbers have imaginary part = 0.
// No structs, classes, pointers, stringstreams, or iomanip.
// ---------- Complex number calculations ----------
void complexMultiply(float ar, float ai, float br, float bi,
                     float &r, float &im) { r = ar * br - ai * bi; im = ar * bi + ai * br; }
void complexDivide(float ar, float ai, float br, float bi,
                   float &r, float &im) {
    double realB = br; double imagB = bi;
    double d = realB * realB + imagB * imagB; r = (ar * realB + ai * imagB) / d;
    im = (ai * realB - ar * imagB) / d;
}
// ---------- Reading input ----------
bool digit(char c) { return c >= '0' && c <= '9'; }
bool space(char c) { return c == ' ' || c == '\t' || c == '\r'; }
// Convert a string to float using only loops and arithmetic.
// Also accepts numbers such as -2.5, .5, and 1e-3.
bool readFloat(string s, float &result) {
    int n = s.length();
    if(n == 0) return false;
    int i = 0; int sign = 1;
    int digits = 0; double value = 0;
    double place = 0.1;
    if(s[i] == '+' || s[i] == '-') { if(s[i] == '-') sign = -1; i++; }
    while(i < n && digit(s[i])) { value = value * 10 + (s[i] - '0'); digits++; i++; }
    if(i < n && s[i] == '.') {
        i++;
        while(i < n && digit(s[i])) {
            value = value + (s[i] - '0') * place; place = place / 10;
        }
    }
    if(digits == 0) return false;
    // Optional scientific notation.
    if(i < n && (s[i] == 'e' || s[i] == 'E')) {
        i++; int exponent = 0;
        int expSign = 1; int expDigits = 0;
        if(i < n && (s[i] == '+' || s[i] == '-')) { if(s[i] == '-') expSign = -1; i++; }
        while(i < n && digit(s[i])) {
            exponent = exponent * 10 + (s[i] - '0');
            if(exponent > 1000) return false;
            expDigits++; i++;
        }
        if(expDigits == 0) return false;
        for(int j = 0; j < exponent; j++) { if(expSign == 1) value = value * 10; else value = value / 10; }
    }
    if(i != n || !(value <= 3.402823466e38)) return false;
    result = sign * value;
    return true;
}
bool readImaginary(string s, float &im) {
    if(s == "" || s == "+") { im = 1; return true; }
    if(s == "-") { im = -1; return true; }
    return readFloat(s, im);
}
// Examples: 5, -2.5, i, -i, 2i, 3+2i, 3-2i.
bool readNumber(string s, float &r, float &im) {
    r = 0; im = 0;
    int n = s.length();
    if(n == 0) return false;
    if(s[n-1] != 'i') return readFloat(s, r);
    s = s.substr(0, n-1); n = s.length();
    int split = -1;
    for(int i = 1; i < n; i++) {
        if((s[i] == '+' || s[i] == '-') &&
           s[i-1] != 'e' && s[i-1] != 'E') { split = i; break; }
    }
    if(split == -1) return readImaginary(s, im);
    if(!readFloat(s.substr(0, split), r)) return false;
    return readImaginary(s.substr(split), im);
}
bool readMatrix(string s, float r[100][100], float im[100][100],
                int &rows, int &cols) {
    int n = s.length();
    if(n < 3 || s[0] != '[' || s[n-1] != ']') return false;
    rows = 0; cols = 0;
    int col = 0; string token = "";
    // Read the characters between the two brackets.
    for(int i = 1; i < n; i++) {
        char c = s[i];
        if(space(c) || c == ';' || c == ']') {
            if(token != "") {
                if(rows >= 100 || col >= 100) return false;
                if(!readNumber(token, r[rows][col], im[rows][col])) return false;
                col++; token = "";
            }
            if(c == ';' || c == ']') {
                if(col == 0 || rows >= 100) return false;
                if(rows == 0) cols = col;
                if(col != cols) return false;
                rows++; col = 0;
                if(c == ']' && i != n-1) return false;
            }
        } else token = token + c;
    }
    return rows > 0;
}
bool readPower(string s, int &p) {
    int n = s.length();
    if(n == 0) return false;
    p = 0; int i = 0;
    if(s[0] == '+') i++;
    if(i == n) return false;
    while(i < n) {
        if(!digit(s[i])) return false;
        int d = s[i] - '0';
        // Prevent integer overflow.
        if(p > (2147483647 - d) / 10) return false;
        p = p * 10 + d; i++;
    }
    return p > 0;
}
// ---------- Printing output ----------
// Round to four decimal places, without iomanip.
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
// ---------- Matrix operations ----------
bool addSubtract(float ar[100][100], float ai[100][100],
                 float br[100][100], float bi[100][100],
                 float cr[100][100], float ci[100][100],
                 int ra, int ca, int rb, int cb, int sign) {
    if(ra != rb || ca != cb) return false;
    for(int i = 0; i < ra; i++)
        for(int j = 0; j < ca; j++) { cr[i][j] = ar[i][j] + sign * br[i][j]; ci[i][j] = ai[i][j] + sign * bi[i][j]; }
    return true;
}
bool multiplication(float ar[100][100], float ai[100][100],
                    float br[100][100], float bi[100][100],
                    float cr[100][100], float ci[100][100],
                    int ra, int ca, int rb, int cb) {
    if(ca != rb) return false;
    for(int i = 0; i < ra; i++) {
        for(int j = 0; j < cb; j++) {
            cr[i][j] = 0; ci[i][j] = 0;
            for(int k = 0; k < ca; k++) {
                float r, im;
                complexMultiply(ar[i][k], ai[i][k],
                                br[k][j], bi[k][j], r, im);
                cr[i][j] = cr[i][j] + r; ci[i][j] = ci[i][j] + im;
            }
        }
    }
    return true;
}
void copyMatrix(float ar[100][100], float ai[100][100],
                float br[100][100], float bi[100][100],
                int rows, int cols) {
    for(int i = 0; i < rows; i++)
        for(int j = 0; j < cols; j++) { br[i][j] = ar[i][j]; bi[i][j] = ai[i][j]; }
}
void identityMatrix(float r[100][100], float im[100][100], int n) {
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++) { if(i == j) r[i][j] = 1; else r[i][j] = 0; im[i][j] = 0; }
}
bool power(float ar[100][100], float ai[100][100],
           float cr[100][100], float ci[100][100],
           int rows, int cols, int p) {
    if(rows != cols || p <= 0) return false;
    float baseR[100][100], baseI[100][100]; float tempR[100][100], tempI[100][100];
    copyMatrix(ar, ai, baseR, baseI, rows, cols); identityMatrix(cr, ci, rows);
    // Repeated squaring: uses ordinary multiplication and a while loop.
    while(p > 0) {
        if(p % 2 == 1) {
            multiplication(cr, ci, baseR, baseI, tempR, tempI,
                           rows, cols, rows, cols);
            copyMatrix(tempR, tempI, cr, ci, rows, cols);
        }
        p = p / 2;
        if(p > 0) {
            multiplication(baseR, baseI, baseR, baseI, tempR, tempI,
                           rows, cols, rows, cols);
            copyMatrix(tempR, tempI, baseR, baseI, rows, cols);
        }
    }
    return true;
}
void transpose(float ar[100][100], float ai[100][100],
               float cr[100][100], float ci[100][100],
               int rows, int cols) {
    for(int i = 0; i < rows; i++)
        for(int j = 0; j < cols; j++) { cr[j][i] = ar[i][j]; ci[j][i] = ai[i][j]; }
}
void swapRows(float r[100][100], float im[100][100],
              int row1, int row2, int cols) {
    for(int j = 0; j < cols; j++) {
        float temp = r[row1][j]; r[row1][j] = r[row2][j];
        r[row2][j] = temp; temp = im[row1][j];
        im[row1][j] = im[row2][j]; im[row2][j] = temp;
    }
}
// Choose the largest available pivot to reduce rounding errors.
int findPivot(float r[100][100], float im[100][100], int n, int k) {
    int best = k;
    for(int i = k+1; i < n; i++)
        if(hypot(r[i][k], im[i][k]) > hypot(r[best][k], im[best][k])) best = i;
    return best;
}
// Gauss-Jordan: find the inverse and determinant with the same row operations.
bool eliminate(float ar[100][100], float ai[100][100],
               float cr[100][100], float ci[100][100],
               int n, float &dr, float &di, bool needInverse) {
    float r[100][100], im[100][100]; copyMatrix(ar, ai, r, im, n, n);
    if(needInverse) identityMatrix(cr, ci, n);
    dr = 1; di = 0;
    for(int k = 0; k < n; k++) {
        int p = findPivot(r, im, n, k);
        if(r[p][k] == 0 && im[p][k] == 0) { dr = 0; di = 0; return false; }
        if(p != k) { swapRows(r, im, p, k, n); if(needInverse) swapRows(cr, ci, p, k, n); dr = -dr; di = -di; }
        float pr = r[k][k], pi = im[k][k], tr, ti;
        if(!needInverse) { complexMultiply(dr, di, pr, pi, tr, ti); dr = tr; di = ti; }
        if(needInverse) {
            // Normalize the pivot row of A and the identity matrix.
            for(int j = 0; j < n; j++) {
                complexDivide(r[k][j], im[k][j], pr, pi, tr, ti); r[k][j] = tr; im[k][j] = ti;
                complexDivide(cr[k][j], ci[k][j], pr, pi, tr, ti); cr[k][j] = tr; ci[k][j] = ti;
            }
            r[k][k] = 1; im[k][k] = 0;
        }
        // For determinant, eliminate only below the pivot;
        // for inverse, eliminate all other rows.
        int start = k + 1;
        if(needInverse) start = 0;
        for(int i = start; i < n; i++) {
            if(i == k) continue;
            float fr, fi;
            if(needInverse) { fr = r[i][k]; fi = im[i][k]; }
            else complexDivide(r[i][k], im[i][k], pr, pi, fr, fi);
            for(int j = 0; j < n; j++) {
                complexMultiply(fr, fi, r[k][j], im[k][j], tr, ti);
                r[i][j] = r[i][j] - tr; im[i][j] = im[i][j] - ti;
                if(needInverse) {
                    complexMultiply(fr, fi, cr[k][j], ci[k][j], tr, ti);
                    cr[i][j] = cr[i][j] - tr; ci[i][j] = ci[i][j] - ti;
                }
            }
            r[i][k] = 0; im[i][k] = 0;
        }
    }
    return true;
}
bool inverse(float ar[100][100], float ai[100][100],
             float cr[100][100], float ci[100][100], int rows, int cols) {
    float dr, di;
    if(rows != cols) return false;
    return eliminate(ar, ai, cr, ci, rows, dr, di, true);
}
bool division(float ar[100][100], float ai[100][100],
              float br[100][100], float bi[100][100],
              float cr[100][100], float ci[100][100],
              int ra, int ca, int rb, int cb) {
    if(rb != cb || ca != rb) return false;
    float invR[100][100], invI[100][100];
    if(!inverse(br, bi, invR, invI, rb, cb)) return false;
    return multiplication(ar, ai, invR, invI, cr, ci, ra, ca, rb, cb);
}
// ---------- Main function ----------
int main() {
    float A_real[100][100], A_imag[100][100]; float B_real[100][100], B_imag[100][100];
    float C_real[100][100], C_imag[100][100]; int ra, ca, rb, cb, rc, cc;
    string input, op;
    if(!getline(cin, input) ||
       !readMatrix(input, A_real, A_imag, ra, ca)) { cout << "ERROR"; return 0; }
    if(!getline(cin, op)) { cout << "ERROR"; return 0; }
    bool ok = false; bool fourDecimals = false;
    rc = ra; cc = ca;
    if(op == "D") {
        float dr, di;
        if(ra != ca) cout << "ERROR";
        else { eliminate(A_real, A_imag, C_real, C_imag, ra, dr, di, false); printNumber(dr, di, false); }
        return 0;
    } else if(op == "T") {
        transpose(A_real, A_imag, C_real, C_imag, ra, ca); rc = ca;
        cc = ra; ok = true;
    } else if(op == "I") { ok = inverse(A_real, A_imag, C_real, C_imag, ra, ca); fourDecimals = true; }
    else if(op == "^") { int p; if(getline(cin, input) && readPower(input, p)) ok = power(A_real, A_imag, C_real, C_imag, ra, ca, p); }
    else if(op == "+" || op == "-" || op == "*" || op == "/") {
        if(getline(cin, input) &&
           readMatrix(input, B_real, B_imag, rb, cb)) {
            if(op == "+") ok = addSubtract(A_real, A_imag, B_real, B_imag, C_real, C_imag, ra, ca, rb, cb, 1);
            else if(op == "-") ok = addSubtract(A_real, A_imag, B_real, B_imag, C_real, C_imag, ra, ca, rb, cb, -1);
            else if(op == "*") {
                ok = multiplication(A_real, A_imag, B_real, B_imag,
                                    C_real, C_imag, ra, ca, rb, cb);
                cc = cb;
            } else {
                ok = division(A_real, A_imag, B_real, B_imag,
                              C_real, C_imag, ra, ca, rb, cb);
                cc = cb; fourDecimals = true;
            }
        }
    }
    if(ok) printMatrix(C_real, C_imag, rc, cc, fourDecimals);
    else cout << "ERROR";
    return 0;
}