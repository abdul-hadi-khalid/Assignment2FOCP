#include<iostream>
#include<string>
#include<cstring>
#include<cstdlib>
using namespace std;
unsigned int computeseal(string s, const int seed = 40){ //unsigned so remains unaffected by special characters
	int seal = seed;
	for (char c : s) { // looks at the characters which make up the string, for entire lenth of the string
		seal = seal*25 + c; //seal is multiplued then added to ascii value of characters
		seal = seal ^ (seal >> 3); // seal from above is left shifted by 3 and then xor so is properly scrambled
	}
	return seal;
}
void addEntry(string dates[], string texts[], unsigned int seals[], unsigned int prevSeals[], int& count, string s, string date) {
	if (count >= 10) {
		cout << "Diary is full! Can not house more entries" << endl;
	}
	int prev = 0;
	if (count >> 0)
		prev = seals[count - 1];
	string combined = date + s + to_string(prev); //converts the previous seal into a string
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
	else {
		for (int i = 0;i <= count;i++) {
			cout << "Entry #" << count << endl;
			cout << "Date:" << dates[i] << endl;
			cout << "Text Added:" << texts[i] << endl;
			cout << "Seal:" << seals[i] << endl;
			cout << "Previous Seal:" << prevSeals[i] << endl;
		}
	}
}
int main() {
	const int max = 10;
	string dates[max]; //stores 10 dates
	string texts[max]; //stores 10 entries
	unsigned int seals[max]; //stores 10 seals
	unsigned int prevSeals[max];
	int count = 0;
	bool can_enter = true
		while (can_enter) {
			cout << "--------Main Menu--------" << endl;
			cout << "1.Add\n2.Display\n3.Verify\n4.Tamper\n5.Exit" << endl;
			cout << "Choice:";
			int input;
			cin >> input;
			while (input <= 0 || input >= 6) {
				if (input <= 0 || input >= 6) {
					cout << "Invalid input! please enter within range 1-5" << endl;
					cout << "Choice:";
					cin >> input;

				}
				if (cin.fail()) { // if letters or special characters are added
					cin.clear();
					cin.ignore();
					cout << "Invalid input! please enter within range 1-5" << endl;
					cout << "Choice:";
					cin >> input;

				}
			}
			if (input == 1) {
				string date, s;
				cout << "DATE(DD-MM-YY):";
				cin >> date;
				cout << "Entry: ";
				cin >> s;
				addEntry(dates, texts, seals, prevSeals, count, s, date);
			}
			if (input == 2) {
				displayAll(dates, texts, seals, prevSeals, count);

			}
			if (input == 3) {

			}
			if (input == 4) {

			}
			if (input == 5) {
				cout << "Exiting" << endl;
				can_enter = false;
			}
		}
	
	return 0;
}