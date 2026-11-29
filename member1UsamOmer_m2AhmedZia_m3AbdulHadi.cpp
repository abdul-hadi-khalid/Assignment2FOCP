#include <iostream>
#include <string>
using namespace std;

const int MAX = 10;
const unsigned int SEED = 4503 + 3110 + 7754;

// Makes a seal from the given text.
unsigned int computeseal(string s, const unsigned int seed = SEED) {
    unsigned long long seal = seed;

    for (char c : s) {
        unsigned int ch = (unsigned char)c;

        seal = seal ^ (ch + 165);
        seal = (seal * 1000003 + ch) % 100000007;
    }

    return (unsigned int)seal;
}

// Adds a new entry to the diary.
void addEntry(string dates[], string texts[],
              unsigned int seals[], unsigned int prevSeals[],
              int& count, string s, string date) {

    if (count >= MAX) {
        cout << "Diary is full! Cannot house more entries." << endl;
        return;
    }

    unsigned int prev = 0;

    if (count > 0)
        prev = seals[count - 1];

    string combined = date + s + to_string(prev);

    dates[count] = date;
    texts[count] = s;
    prevSeals[count] = prev;
    seals[count] = computeseal(combined);

    count++;

    cout << "Entry Added!" << endl;
}

// Displays all entries.
void displayAll(string dates[], string texts[],
                unsigned int seals[], unsigned int prevSeals[],
                int count) {

    if (count == 0) {
        cout << "Diary Is Empty!" << endl;
        return;
    }

    for (int i = 0; i < count; i++) {
        cout << "\n";
        cout << "Entry #" << i + 1 << endl;
        cout << "Date: " << dates[i] << endl;
        cout << "Text Added: " << texts[i] << endl;
        cout << "Seal: " << seals[i] << endl;
        cout << "Previous Seal: " << prevSeals[i] << endl;
    }
}

// Verifies the diary.
bool verifyDiary(string dates[], string texts[],
                 unsigned int seals[], unsigned int prevSeals[],
                 int count) {

    for (int i = 0; i < count; i++) {

        // Check (a): Recalculate the seal from the saved entry.
        string combined = dates[i] + texts[i] + to_string(prevSeals[i]);

        if (computeseal(combined) != seals[i]) {
            cout << "FAIL at entry " << i + 1
                 << ": seal does not match the text (check a)" << endl;
            return false;
        }

        // Check (b): Check the link to the previous entry.
        unsigned int expectedPrev = 0;

        if (i > 0)
            expectedPrev = seals[i - 1];

        if (prevSeals[i] != expectedPrev) {
            cout << "FAIL at entry " << i + 1
                 << ": previous seal does not match (check b)" << endl;
            return false;
        }
    }

    cout << "Diary is OK. No tampering found." << endl;
    return true;
}

// Task 4: Allows the user to tamper with an entry.
void tamperEntry(string dates[], string texts[],
                 unsigned int seals[], unsigned int prevSeals[],
                 int count) {

    if (count == 0) {
        cout << "Diary Is Empty!" << endl;
        return;
    }

    int entry;

    cout << "Enter the entry number to tamper with (1-"
         << count << "): ";

    // Validate the entry number.
    while (true) {
        if (cin >> entry && entry >= 1 && entry <= count)
            break;

        if (cin.eof())
            return;

        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid entry number! Enter a number from 1 to "
             << count << ": ";
    }

    // Convert the diary entry number into an array index.
    int index = entry - 1;

    cin.ignore(1000, '\n');

    cout << "Current text: " << texts[index] << endl;
    cout << "Enter the new text: ";

    // Overwrite the existing text.
    getline(cin, texts[index]);

    cout << "Entry #" << entry << " has been tampered with!" << endl;

    /*
    If only entry 2 is edited, entry 3 may also fail because its
    previous seal still contains the old seal of entry 2.
    The chain is broken, so later entries can also fail verification.
    */

    int choice;

    cout << "\nDo you want to re-seal this entry?" << endl;
    cout << "1. Yes (re-seal only this entry)" << endl;
    cout << "2. No (leave the old seal)" << endl;
    cout << "Choice: ";

    while (true) {
        if (cin >> choice && (choice == 1 || choice == 2))
            break;

        if (cin.eof())
            return;

        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid choice! Enter 1 or 2: ";
    }

    if (choice == 1) {
        string combined = dates[index] + texts[index]
                        + to_string(prevSeals[index]);

        seals[index] = computeseal(combined);

        cout << "Entry #" << entry << " has been re-sealed." << endl;

        // Optional demonstration of repairing the next link.
        if (index + 1 < count) {
            cout << "\nDo you want to update the previous seal of entry #"
                 << entry + 1 << "?" << endl;
            cout << "1. Yes" << endl;
            cout << "2. No" << endl;
            cout << "Choice: ";

            while (true) {
                if (cin >> choice && (choice == 1 || choice == 2))
                    break;

                if (cin.eof())
                    return;

                cin.clear();
                cin.ignore(1000, '\n');

                cout << "Invalid choice! Enter 1 or 2: ";
            }

            if (choice == 1) {
                prevSeals[index + 1] = seals[index];

                cout << "Previous seal of entry #" << entry + 1
                     << " has been updated." << endl;
            }
        }
    }
}

int main() {

    string dates[MAX];
    string texts[MAX];

    unsigned int seals[MAX];
    unsigned int prevSeals[MAX];

    int count = 0;
    bool can_enter = true;

    while (can_enter) {

        cout << "\n--------Main Menu--------" << endl;
        cout << "1. Add" << endl;
        cout << "2. Display" << endl;
        cout << "3. Verify" << endl;
        cout << "4. Tamper" << endl;
        cout << "5. Exit" << endl;

        int input;

        // Validate the menu option.
        while (true) {
            cout << "Choice: ";

            if (cin >> input && input >= 1 && input <= 5)
                break;

            if (cin.eof())
                return 0;

            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid input! Please enter a number from 1 to 5."
                 << endl;
        }

        cin.ignore(1000, '\n');

        if (input == 1) {

            string date, s;

            cout << "DATE (DD-MM-YY) (Enter without dashes): ";
            getline(cin, date);

            cout << "Entry: ";
            getline(cin, s);

            addEntry(dates, texts, seals, prevSeals,
                     count, s, date);
        }

        else if (input == 2) {
            displayAll(dates, texts, seals, prevSeals, count);
        }

        else if (input == 3) {

            if (count == 0)
                cout << "Diary Is Empty!" << endl;
            else
                verifyDiary(dates, texts, seals, prevSeals, count);
        }

        else if (input == 4) {
            tamperEntry(dates, texts, seals, prevSeals, count);
        }

        else if (input == 5) {
            cout << "Exiting" << endl;
            can_enter = false;
        }
    }

    return 0;
}
