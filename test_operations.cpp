#include <iostream>
#include <cmath>
using namespace std;

void complexMultiply(float ar, float ai, float br, float bi,
                     float &r, float &im) {
    r = ar * br - ai * bi;
    im = ar * bi + ai * br;
}

void complexDivide(float ar, float ai, float br, float bi,
                   float &r, float &im) {
    double realB = br;
    double imagB = bi;
    double d = realB * realB + imagB * imagB;
    r = (ar * realB + ai * imagB) / d;
    im = (ai * realB - ar * imagB) / d;
}

bool addSubtract(float ar[100][100], float ai[100][100],
                 float br[100][100], float bi[100][100],
                 float cr[100][100], float ci[100][100],
                 int ra, int ca, int rb, int cb, int sign) {
    if (ra != rb || ca != cb) return false;
    for (int i = 0; i < ra; i++)
        for (int j = 0; j < ca; j++) {
            cr[i][j] = ar[i][j] + sign * br[i][j];
            ci[i][j] = ai[i][j] + sign * bi[i][j];
        }
    return true;
}

bool multiplication(float ar[100][100], float ai[100][100],
                    float br[100][100], float bi[100][100],
                    float cr[100][100], float ci[100][100],
                    int ra, int ca, int rb, int cb) {
    if (ca != rb) return false;
    for (int i = 0; i < ra; i++) {
        for (int j = 0; j < cb; j++) {
            cr[i][j] = 0;
            ci[i][j] = 0;
            for (int k = 0; k < ca; k++) {
                float r, im;
                complexMultiply(ar[i][k], ai[i][k],
                                br[k][j], bi[k][j], r, im);
                cr[i][j] = cr[i][j] + r;
                ci[i][j] = ci[i][j] + im;
            }
        }
    }
    return true;
}

void copyMatrix(float ar[100][100], float ai[100][100],
                float br[100][100], float bi[100][100],
                int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            br[i][j] = ar[i][j];
            bi[i][j] = ai[i][j];
        }
}

void identityMatrix(float r[100][100], float im[100][100], int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (i == j) r[i][j] = 1;
            else r[i][j] = 0;
            im[i][j] = 0;
        }
}

bool power(float ar[100][100], float ai[100][100],
           float cr[100][100], float ci[100][100],
           int rows, int cols, int p) {
    if (rows != cols || p <= 0) return false;
    float baseR[100][100], baseI[100][100];
    float tempR[100][100], tempI[100][100];
    copyMatrix(ar, ai, baseR, baseI, rows, cols);
    identityMatrix(cr, ci, rows);
    // Repeated squaring: uses ordinary multiplication and a while loop.
    while (p > 0) {
        if (p % 2 == 1) {
            multiplication(cr, ci, baseR, baseI, tempR, tempI,
                           rows, cols, rows, cols);
            copyMatrix(tempR, tempI, cr, ci, rows, cols);
        }
        p = p / 2;
        if (p > 0) {
            multiplication(baseR, baseI, baseR, baseI, tempR, tempI,
                           rows, cols, rows, cols);
            copyMatrix(tempR, tempI, baseR, baseI, rows, cols);
        }
    }
    return true;
}

void printMatrix(float r[100][100], float im[100][100], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        cout << "  [ ";
        for (int j = 0; j < cols; j++) {
            cout << r[i][j] << (im[i][j] >= 0 ? "+" : "") << im[i][j] << "i  ";
        }
        cout << "]\n";
    }
}

int main() {
    float ar[100][100] = {0}, ai[100][100] = {0};
    float br[100][100] = {0}, bi[100][100] = {0};
    float cr[100][100] = {0}, ci[100][100] = {0};

    cout << "=== Complex Matrix Engine Standalone Tests ===\n\n";

    // Test 1: Dimension Validation (Edge Case)
    bool ok1 = multiplication(ar, ai, br, bi, cr, ci, 2, 3, 2, 2);
    cout << "Test 1 (Dimension mismatch 2x3 * 2x2): "
         << (!ok1 ? "PASS (correctly returned false)" : "FAIL") << "\n\n";

    // Test 2: 2x2 Complex Matrix Multiplication (Happy Path)
    // A = [ 1+1i   0 ]    B = [ 2-1i   0 ]
    //     [  0    1+0i]       [  0    1+0i]
    // Expected (0,0): (1+i)(2-i) = 3+1i
    ar[0][0] = 1; ai[0][0] = 1;  ar[1][1] = 1; ai[1][1] = 0;
    br[0][0] = 2; bi[0][0] = -1; br[1][1] = 1; bi[1][1] = 0;

    bool ok2 = multiplication(ar, ai, br, bi, cr, ci, 2, 2, 2, 2);
    cout << "Test 2 (2x2 Multiplication):\n";
    if (ok2) {
        printMatrix(cr, ci, 2, 2);
        cout << "  -> Expected top-left: 3+1i\n\n";
    }

    // Test 3: Matrix Power (Repeated Squaring: A^4)
    // Using A = [ 1+1i   0 ]
    //           [  0    2+0i]
    // Expected: [-4+0i, 0] / [0, 16+0i]
    ar[1][1] = 2; ai[1][1] = 0;
    bool ok3 = power(ar, ai, cr, ci, 2, 2, 4);
    cout << "Test 3 (Matrix Power A^4 via Repeated Squaring):\n";
    if (ok3) {
        printMatrix(cr, ci, 2, 2);
        cout << "  -> Expected: [-4+0i, 0] / [0, 16+0i]\n";
    }

    return 0;
}
