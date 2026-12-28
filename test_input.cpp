#include <iostream>
#include <string>
#include <cmath>
using namespace std;

bool digit(char c) { return c >= '0' && c <= '9'; }

bool space(char c) { return c == ' ' || c == '\t' || c == '\r'; }

//string to float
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
    digits++; i++;
 }
    }
if(digits == 0) return false;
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

//reads the imaginary part of a complex number.
bool readImaginary(string s, float &im) {
if(s == "" || s == "+") { im = 1; return true; }
if(s == "-") { im = -1; return true; }
return readFloat(s, im);
}

//separates real and imaginary parts.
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
//Prevent overflow.
if(p > (2147483647 - d) / 10) return false;
p = p * 10 + d; i++;
}
return p > 0;
}

//test main.  
int main() {
float r[100][100], im[100][100];
int rows, cols, p;
if(readMatrix("[1 2i;3 -4.5]", r, im, rows, cols)
&& rows == 2 && cols == 2
&& r[0][0] == 1 && im[0][1] == 2
&& r[1][1] == -4.5)
cout << "Valid Matrix: PASS" << endl;
else
cout << "Valid Matrix: FAIL" << endl;
if(!readMatrix("[1 2;3]", r, im, rows, cols))
cout << "Invalid Matrix: PASS" << endl;
else
cout << "Invalid Matrix: FAIL" << endl;
if(readPower("3", p) && p == 3)
cout << "Valid Power: PASS" << endl;
else
cout << "Valid Power: FAIL" << endl;
if(!readPower("2.5", p))
cout << "Invalid Power: PASS" << endl;
else
cout << "Invalid Power: FAIL" << endl;
return 0;
}