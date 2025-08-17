#include "number.h"

using namespace std;

string String(complex num) {
    return num.string();
}
string String(double num) {
    return to_string(num);
}

