#include <iostream>
#include <vector>
#include <utility>
#include <string>
#include <sstream>

//! Total number of calls made to sort(a, l, r)
static int callCount = 0;

//! Print the whole array, with the range a[l .. r-1] being sorted shown in { }
static void printArray(const std::vector<int>& a, int l, int r) {
    for (int k = 0; k < static_cast<int>(a.size()); ++k) {
        if (k == l) std::cout << "{ ";
        std::cout << a[k] << ' ';
        if (k == r - 1) std::cout << "} ";
    }
}

// Sorts a[l .. r-1]
static void sort(std::vector<int>& a, int l, int r)
{
    //! Give this call a unique number
    const int callId = ++callCount;
    int size = r - l;
    std::cout << "\nStep# " << callId << "\tl: " << l << "\tr: " << r
              << "\tsz: " << size << "\tar ";
    printArray(a, l, r);
    if (size <= 1) {
        std::cout << "\nSize = \t" << size << "\tReturn";
        return;
    } else if (size == 2) {
        if (a[l] > a[l + 1]) {
            std::swap(a[l], a[l + 1]);
            std::cout << "\n\tSwapped a{" << l << "} and a{" << l + 1 << "}\tarray \t";
            printArray(a, l, r);
        }
    } else {
        int i = size / 3;  //! Get the approx ceil 1/3 index value
        sort(a, l, r - i);  // sort first 2/3
        sort(a, l + i, r);  // sort last 2/3
        sort(a, l, r - i);  // sort first 2/3 again
    }
}

static void sort(std::vector<int>& a) {
    callCount = 0;
    sort(a, 0, static_cast<int>(a.size()));
}

int main() {
    //! Read integers inside curly braces, e.g. {9, 4, 7, 1}
    std::cout << "Please enter integer values to sort inside curly braces, e.g. {9, 4, 7, 1} \n";
    std::string input;
    std::getline(std::cin, input, '}');  // read everything up to '}'
    if (!std::cin || std::cin.eof()) {  // hit EOF before finding '}'
        std::cerr << "error: input must end with '}'\n";
        return 1;
    }
    const std::size_t open = input.find('{');
    if (open == std::string::npos || input.find_first_not_of(" \t\r\n") != open) {
        std::cerr << "error: input must start with '{'\n";
        return 1;
    }
    std::string body = input.substr(open + 1);
    for (char& c : body) if (c == ',') c = ' ';  // allow commas as separators

    std::vector<int> a;
    std::istringstream iss(body);
    for (int value; iss >> value;) a.push_back(value);
    if (!iss.eof()) {
        std::cerr << "error: values inside {} must be integers\n";
        return 1;
    }

    sort(a);

    //! Display the final output
    std::cout << "\n**** Final sorted result ****\n";
    for (const int x : a) std::cout << x << ' ';
    std::cout << "\nTotal calls to sort: " << callCount;
    std::cout << "\n**** Sorting complete ****\n";
    return 0;
}
