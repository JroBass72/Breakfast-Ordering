//Breakfast Order -- inputs, tallies order total
//CSIS 111-Section 6 -Lab 6
// Jason Roath

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <limits>
#include <cctype>

using namespace std;

struct MenuItemType {
    string menuItem = "";
    double menuPrice = 0.0;
    bool isOrdered = false;
};

// =========================
// FUNCTION PROTOTYPES
// =========================
void getData(MenuItemType menuList[], int size);
void showMenu(const MenuItemType menuList[], int size);
double processOrder(const string& input,
    const MenuItemType menuList[],
    int size,
    vector<string>& orderedItems,
    vector<double>& orderedPrices);
void printCheck(double subtotal,
    const vector<string>& orderedItems,
    const vector<double>& orderedPrices);

// =========================
// SMART TOKEN PARSER
// =========================
struct ParsedToken {
    int qty;
    string code;
    string style;
};

ParsedToken parseToken(const string& token) {
    ParsedToken result;
    result.qty = 1;
    result.code = "";
    result.style = "";

    string digits = "";
    for (char ch : token) {
        if (isdigit(ch)) digits += ch;
    }
    if (!digits.empty()) result.qty = stoi(digits);

    string validCodes = "ebpgufktchoam";
    for (char ch : token) {
        ch = tolower(ch);
        if (validCodes.find(ch) != string::npos) {
            result.code = string(1, ch);
            break;
        }
    }

    if (result.code == "e") {
        for (char ch : token) {
            ch = tolower(ch);
            if (ch == 'f') { result.style = "f"; break; }
            if (ch == 's') { result.style = "s"; break; }
        }
        if (result.style == "") result.style = "s";
    }

    return result;
}

// =========================
// MAIN
// =========================

int main() {
    //In cout statement below SUBSTITUTE your name and lab number
    cout << "Jason Roath - Lab 6" << endl << endl;

    const int SIZE = 13;
    MenuItemType menuList[SIZE];

    getData(menuList, SIZE);
    showMenu(menuList, SIZE);

    double subtotal = 0.0;
    string input;

    vector<string> orderedItems;
    vector<double> orderedPrices;

    cout << "\nEnter items or T for total (C for codes):\n";

    while (true) {
        getline(cin, input);

        if (input == "C" || input == "c") {
            cout << "\nSecret Cheat Sheet (Item Codes):\n";
            cout << "---------------------------------------------\n";
            cout << "e = eggs (f = fried, s = scrambled)\n";
            cout << "b = bacon\n";
            cout << "p = hashed potatoes\n";
            cout << "g = grits\n";
            cout << "u = muffin\n";
            cout << "f = French toast\n";
            cout << "k = pancake\n";
            cout << "t = toast\n";
            cout << "c = coffee\n";
            cout << "h = tea\n";
            cout << "o = orange juice\n";
            cout << "a = apple juice\n";
            cout << "m = milk\n";
            cout << "---------------------------------------------\n\n";
            continue;
        }

        if (input == "T" || input == "t") break;

        double orderTotal = processOrder(input, menuList, SIZE,
            orderedItems, orderedPrices);

        subtotal += orderTotal;

        cout << "\nEnter another item or T for the total (C for codes):\n";
    }

    printCheck(subtotal, orderedItems, orderedPrices);

    return 0;
}

// =========================
// FUNCTION DEFINITIONS
// =========================

void getData(MenuItemType menuList[], int size) {
    ifstream in("menu.txt");
    if (!in) {
        cout << "ERROR: menu.txt not found.\n";
        exit(1);
    }

    string line;

    for (int i = 0; i < size; i++) {
        getline(in, line);

        int pos = line.find_last_of(' ');
        menuList[i].menuItem = line.substr(0, pos);
        menuList[i].menuPrice = stod(line.substr(pos + 1));
        menuList[i].isOrdered = false;
    }

    in.close();
}

void showMenu(const MenuItemType menuList[], int size) {
    cout << "\nMENU";
    cout << "\n---------------------------------------------\n";
    cout << left << setw(25) << "Item" << right << setw(10) << "Price" << endl;
    cout << "---------------------------------------------\n";

    for (int i = 0; i < size; i++) {
        cout << left << setw(25) << menuList[i].menuItem
            << right << setw(10) << fixed << setprecision(2)
            << menuList[i].menuPrice << endl;
    }

    cout << "---------------------------------------------\n";
}

double processOrder(const string& input,
    const MenuItemType menuList[],
    int size,
    vector<string>& orderedItems,
    vector<double>& orderedPrices) {

    stringstream ss(input);
    vector<string> tokens;
    string token;

    while (ss >> token) tokens.push_back(token);

    double total = 0.0;

    int pendingQty = -1;
    string pendingCode = "";
    string pendingStyle = "";

    auto processItem = [&](int qty, const string& code, const string& styleToken) {
        string style = styleToken;

        if (code == "m" && qty == 1 && styleToken == "") {
            cout << "You typed 'm'. Did you mean milk (m) or muffin (u)? ";
            string clarify;
            cin >> clarify;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (clarify == "u" || clarify == "U") {
                double line = qty * menuList[4].menuPrice;
                cout << qty << " muffin\t" << fixed << setprecision(2) << line << endl;
                orderedItems.push_back("Muffin");
                orderedPrices.push_back(line);
                total += line;
                return;
            }
        }

        if (code == "e") {
            if (style == "f") style = "fried";
            else style = "scrambled";

            double line = qty * menuList[0].menuPrice;
            cout << qty << " Eggs (" << style << ")\t"
                << fixed << setprecision(2) << line << endl;

            orderedItems.push_back("Eggs (" + style + ")");
            orderedPrices.push_back(line);
            total += line;
        }
        else if (code == "b") {
            double line = qty * menuList[1].menuPrice;
            cout << qty << " pieces of bacon\t" << fixed << setprecision(2) << line << endl;
            orderedItems.push_back("Bacon");
            orderedPrices.push_back(line);
            total += line;
        }
        else if (code == "p") {
            double line = qty * menuList[2].menuPrice;
            cout << qty << " order of hashed potatoes\t" << fixed << setprecision(2) << line << endl;
            orderedItems.push_back("Hashed potatoes");
            orderedPrices.push_back(line);
            total += line;
        }
        else if (code == "g") {
            double line = qty * menuList[3].menuPrice;
            cout << qty << " order of grits\t" << fixed << setprecision(2) << line << endl;
            orderedItems.push_back("Grits");
            orderedPrices.push_back(line);
            total += line;
        }
        else if (code == "u") {
            double line = qty * menuList[4].menuPrice;
            cout << qty << " muffin\t" << fixed << setprecision(2) << line << endl;
            orderedItems.push_back("Muffin");
            orderedPrices.push_back(line);
            total += line;
        }
        else if (code == "f") {
            double line = qty * menuList[5].menuPrice;
            cout << qty << " French Toast\t" << fixed << setprecision(2) << line << endl;
            orderedItems.push_back("French Toast");
            orderedPrices.push_back(line);
            total += line;
        }
        else if (code == "k") {
            double line = qty * menuList[6].menuPrice;
            cout << qty << " pancake\t" << fixed << setprecision(2) << line << endl;
            orderedItems.push_back("Pancake");
            orderedPrices.push_back(line);
            total += line;
        }
        else if (code == "t") {
            double line = qty * menuList[7].menuPrice;
            cout << qty << " order of toast\t" << fixed << setprecision(2) << line << endl;
            orderedItems.push_back("Toast");
            orderedPrices.push_back(line);
            total += line;
        }
        else if (code == "c") {
            double line = qty * menuList[8].menuPrice;
            cout << qty << " coffee\t" << fixed << setprecision(2) << line << endl;
            orderedItems.push_back("Coffee");
            orderedPrices.push_back(line);
            total += line;
        }
        else if (code == "h") {
            double line = qty * menuList[9].menuPrice;
            cout << qty << " tea\t" << fixed << setprecision(2) << line << endl;
            orderedItems.push_back("Tea");
            orderedPrices.push_back(line);
            total += line;
        }
        else if (code == "o") {
            double line = qty * menuList[10].menuPrice;
            cout << qty << " orange juice\t" << fixed << setprecision(2) << line << endl;
            orderedItems.push_back("Orange juice");
            orderedPrices.push_back(line);
            total += line;
        }
        else if (code == "a") {
            double line = qty * menuList[11].menuPrice;
            cout << qty << " apple juice\t" << fixed << setprecision(2) << line << endl;
            orderedItems.push_back("Apple juice");
            orderedPrices.push_back(line);
            total += line;
        }
        else if (code == "m") {
            double line = qty * menuList[12].menuPrice;
            cout << qty << " milk\t" << fixed << setprecision(2) << line << endl;
            orderedItems.push_back("Milk");
            orderedPrices.push_back(line);
            total += line;
        }
        };

    for (size_t i = 0; i < tokens.size(); ++i) {
        ParsedToken pt = parseToken(tokens[i]);

        bool tokenHasDigits = false;
        for (char ch : tokens[i]) {
            if (isdigit(ch)) { tokenHasDigits = true; break; }
        }

        bool hasCode = (pt.code != "");
        bool hasQty = tokenHasDigits;
        bool hasStyle = (pt.style != "");

        if (hasQty && hasCode) {
            processItem(pt.qty, pt.code, pt.style);
            pendingQty = -1;
            pendingCode = "";
            pendingStyle = "";
        }
        else if (hasQty && !hasCode) {
            pendingQty = pt.qty;
        }
        else if (!hasQty && hasCode) {
            pendingCode = pt.code;
            pendingStyle = pt.style;
        }
        else if (tokens[i] == "f" || tokens[i] == "s") {
            pendingStyle = tokens[i];
        }
        else {
            cout << "\033[31mInvalid item code in token: "
                << tokens[i] << "  (Type C for item codes)\033[0m\n";
        }

        bool readyToProcess =
            pendingCode != "" &&
            (
                pendingCode != "e" ||
                pendingStyle != ""
                );

        if (readyToProcess) {
            int qty = (pendingQty != -1 ? pendingQty : 1);
            processItem(qty, pendingCode, pendingStyle);

            pendingQty = -1;
            pendingCode = "";
            pendingStyle = "";
        }
    }

    return total;
}

void printCheck(double subtotal,
    const vector<string>& orderedItems,
    const vector<double>& orderedPrices) {

    cout << "\nYour Order:\n";
    cout << "---------------------------------------------\n";

    for (size_t i = 0; i < orderedItems.size(); i++) {
        ostringstream priceStream;
        priceStream << "$" << fixed << setprecision(2) << orderedPrices[i];
        string price = priceStream.str();

        cout << left << setw(25) << orderedItems[i]
            << right << setw(10) << price << endl;
    }

    cout << "\n\n";
    cout << "---------------------------------------------\n";

    double tax = subtotal * 0.06;
    double total = subtotal + tax;

    ostringstream ssSubtotal, ssTax, ssTotal;
    ssSubtotal << "$" << fixed << setprecision(2) << subtotal;
    ssTax << "$" << fixed << setprecision(2) << tax;
    ssTotal << "$" << fixed << setprecision(2) << total;

    cout << left << setw(25) << "Subtotal:"
        << right << setw(10) << ssSubtotal.str() << endl;

    cout << left << setw(25) << "Tax 6%:"
        << right << setw(10) << ssTax.str() << endl;

    // ⭐ Bold Orange Blend Total Line
    cout << "\033[1;38;5;208m"
        << left << setw(25) << "Total:"
        << right << setw(10) << ssTotal.str()
        << "\033[0m" << endl;


    cout << "\nThank you, have a good day!\n";
}
