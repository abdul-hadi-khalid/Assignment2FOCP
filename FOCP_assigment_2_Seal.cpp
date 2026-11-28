#include<iostream>
#include<string>
using namespace std;

const int MAX = 10;
const unsigned int SEED = 4503 + 3110 + 7754; // replace with the group seed (sum of last 4 digits of every member ID)

unsigned int computeseal(string s, const unsigned int seed = SEED) {
	unsigned long long seal = seed; // unsigned: overflow is well defined, 64 bits so the multiply does not overflow
	for (char c : s) {
		unsigned int ch = (unsigned char)c; // no negative values for special characters
		seal = seal ^ (ch + 165);                  // XOR
		seal = (seal * 1000003 + ch) % 100000007;  // multiply, add, modulo
	}
	return (unsigned int)seal;
}

void addEntry(string dates[], string texts[], unsigned int seals[], unsigned int prevSeals[], int& count, string s, string date) {
	if (count >= MAX) {
		cout << "Diary is full! Can not house more entries" << endl;
		return; // stop here so we do not write past the arrays
	}
	unsigned int prev = 0;
	if (count > 0)
		prev = seals[count - 1];
	string combined = date + s + to_string(prev); // converts the previous seal into a string
	dates[count] = date;
	texts[count] = s;
	prevSeals[count] = prev;
	seals[count] = computeseal(combined);
	count++;
	cout << "Entry Added!" << endl;
}

void displayAll(string dates[], string texts[], unsigned int seals[], unsigned int prevSeals[], int& count) {
	if (count == 0) {
		cout << "Diary Is Empty!" << endl;
		return;
	}
	for (int i = 0; i < count; i++) {
	    cout << " \n";
		cout << "Entry #" << i + 1 << endl;
		cout << "Date:" << dates[i] << endl;
		cout << "Text Added:" << texts[i] << endl;
		cout << "Seal:" << seals[i] << endl;
		cout << "Previous Seal:" << prevSeals[i] << endl;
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
		cout << "--------Main Menu--------" << endl;
		cout << "1.Add\n2.Display\n3.Verify\n4.Tamper\n5.Exit" << endl;
		int input;
		while (true) {
			cout << "Choice:";
			if (cin >> input && input >= 1 && input <= 5)
				break;
			if (cin.eof()) // input ended, stop the program
				return 0;
			cin.clear();              // clear the error if letters were entered
			cin.ignore(1000, '\n');   // remove the bad input
			cout << "Invalid input! please enter within range 1-5" << endl;
		}
		cin.ignore(1000, '\n'); // remove the newline left by the choice
		if (input == 1) {
			string date, s;
			cout << "DATE(DD-MM-YY):";
			getline(cin, date);
			cout << "Entry: ";
			getline(cin, s); // reads the full line, including spaces
			addEntry(dates, texts, seals, prevSeals, count, s, date);
		}
		else if (input == 2) {
			displayAll(dates, texts, seals, prevSeals, count);
		}
		else if (input == 3) {

		}
		else if (input == 4) {

		}
		else if (input == 5) {
			cout << "Exiting" << endl;
			can_enter = false;
		}
	}
	return 0;
}