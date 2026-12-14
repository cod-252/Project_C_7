#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <ctime> 
#include <cmath> 
using namespace std;
const string txt = "Clients.txt";

void ShowMainMenue();
// اساس البرنامج {
enum enClient { ShowClient = 1, AddClient = 2, DeleteClient = 3, UpDateClient = 4, FindClient = 5, ExitP = 6 };

struct stClient {
	string AccoutNumber = "";
	string PinCode = "";
	string Name = "";
	string Phone = "";
	double AccoutBalance = 0;
	bool MarkForDelete = false;
};

vector <string> String_Words(string S1, string dlime = "#//#") {
	vector <string> ReadString;
	short pos = 0;
	string Words = "";

	while ((pos = S1.find(dlime)) != string::npos) {
		Words = S1.substr(0, pos);

		if (Words != "") {
			ReadString.push_back(Words);
		}

		S1.erase(0, Words.length() + dlime.length());
	}
	if (S1 != "") {
		ReadString.push_back(S1);
	}

	return ReadString;
}

stClient EnterStruct(string S1) {
	stClient Client;
	vector <string> SWords;

	SWords = String_Words(S1);

	Client.AccoutNumber = SWords[0];
	Client.PinCode = SWords[1];
	Client.Name = SWords[2];
	Client.Phone = SWords[3];
	Client.AccoutBalance = stod(SWords[4]);

	return Client;
}

vector <stClient> LoadCleintsDataFromFile() {
	fstream MyFile;
	vector <stClient> Reading;

	MyFile.open(txt, ios::in);
	if (MyFile.is_open()) {

		string line;
		stClient C;

		while (getline(MyFile, line)) {
			C = EnterStruct(line);

			Reading.push_back(C);
		}

		MyFile.close();
	}

	return Reading;
}

//اساس البرنامج }

// Show Client 1 {
void PrintShowClientAdd(stClient C) {

	cout << "| " << left << setw(18) << C.AccoutNumber;
	cout << "| " << left << setw(15) << C.PinCode;
	cout << "| " << left << setw(25) << C.Name;
	cout << "| " << left << setw(20) << C.Phone;
	cout << "| " << left << setw(15) << to_string(C.AccoutBalance) << endl;
}

void PrintShowClient() {
	vector <stClient> ReadingFile = LoadCleintsDataFromFile();

	cout << setw(50) << "Client List (" << ReadingFile.size() << ") Client(s).\n";

	cout << "___________________________________________________________________________________________________________\n";
	cout << "| " << left << setw(18) << "Accout Number";
	cout << "| " << left << setw(15) << "Pin Code";
	cout << "| " << left << setw(25) << "Client Name";
	cout << "| " << left << setw(20) << "Phone";
	cout << "| " << left << setw(15) << "Accout Balance" << endl;
	cout << "___________________________________________________________________________________________________________\n";

	if (ReadingFile.size() == 0) {

		cout << "\n\t\t\t\tNo Clients Available In the System!";
	}

	else {
		for (stClient& C : ReadingFile) {
			PrintShowClientAdd(C);
		}
	}
	cout << "\n___________________________________________________________________________________________________________" << endl;
}
// Show Client 1 }

// Add New Client 2 {

bool ClientExistsByAccountNumber(string AccountNumber) {
	vector <stClient> vClients;
	fstream MyFile;
	MyFile.open(txt, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		stClient Client;

		while (getline(MyFile, Line))
		{

			Client = EnterStruct(Line);
			if (Client.AccoutNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}
			vClients.push_back(Client);
		}

		MyFile.close();

	}
	return false;
}

stClient QuestionsAddAccoutClient() {
	stClient Client;

	cout << "Enter Account Number? ";

	// Usage of std::ws will extract allthe whitespace character
	getline(cin >> ws, Client.AccoutNumber);

	while (ClientExistsByAccountNumber(Client.AccoutNumber))
	{
		cout << "\nClient with [" << Client.AccoutNumber << "] already exists, Enter another Account Number? ";
		getline(cin >> ws, Client.AccoutNumber);
	}

	cout << "Enter PinCode? ";
	getline(cin, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter AccountBalance? ";
	cin >> Client.AccoutBalance;

	return Client;
}

string WordsForStorageFile(stClient C1, string dlime = "#//#") {
	string S11 = "";

	S11 += C1.AccoutNumber + dlime;
	S11 += C1.PinCode + dlime;
	S11 += C1.Name + dlime;
	S11 += C1.Phone + dlime;
	S11 += to_string(C1.AccoutBalance);

	return S11;
}

string ReadAccoutNum() {
	string S;
	cout << "Please Enter AccoutNumber? ";
	getline(cin >> ws, S);
	return S;
}

bool FindClientByAccountNumber(vector <stClient>& ReadingFile, string MyReadAccoutnum, stClient& Client) {

	for (stClient& C : ReadingFile) {

		if (C.AccoutNumber == MyReadAccoutnum) {

			Client = C;
			return true;
		}
	}

	return false;
}

vector <stClient> SaveCleintsDataToFile(vector <stClient>& ReadingFile) {
	fstream MyFile;

	MyFile.open(txt, ios::out);

	if (MyFile.is_open()) {

		for (stClient& C1 : ReadingFile) {

			if (C1.MarkForDelete == false) {

				MyFile << WordsForStorageFile(C1) << endl;
			}
		}
		MyFile.close();
	}
	return ReadingFile;
}

void AddDataLineToFile(string stDataLine) {
	fstream MyFile;
	MyFile.open(txt, ios::out | ios::app);

	if (MyFile.is_open())
	{

		MyFile << stDataLine << endl;

		MyFile.close();
	}
}

void AddNewClient() {
	stClient C1;
	C1 = QuestionsAddAccoutClient();

	AddDataLineToFile(WordsForStorageFile(C1));
}

void PrintAddAccoutClient() {
	char AddMore = 'Y';

	do {
		//system("cls");
		cout << "Adding New Client:\n\n";

		AddNewClient();
		cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";
		cin >> AddMore;

	} while (toupper(AddMore) == 'Y');

}

void ShowAddNewClientsScreen() {
	cout << "\n-----------------------------------\n";
	cout << "\tAdd New Clients Screen";
	cout << "\n-----------------------------------\n";

	PrintAddAccoutClient();
}
// Add New Client 2 }

// Delete Client 3 {
bool DecisiontoDelete(vector <stClient>& ReadingFile, string MyReadAccoutnum) {

	for (stClient& C : ReadingFile) {

		if (C.AccoutNumber == MyReadAccoutnum) {

			C.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

void OfferinClient(stClient C1) {

	cout << "\nThe following are the client details:" << endl;

	cout << "--------------------------------\n";
	cout << "Enter AccoutNumber: " << C1.AccoutNumber << endl;
	cout << "Enter Pin Code: " << C1.PinCode << endl;
	cout << "Enter Name: " << C1.Name << endl;
	cout << "Enter Phone: " << C1.Phone << endl;
	cout << "Enter Accout Balance: " << C1.AccoutBalance << endl;
	cout << "--------------------------------" << endl;
}

bool PrintDeleteClient(vector <stClient>& ReadingFile, string Reads) {
	stClient C1;
	char OR = 'N';

	if (FindClientByAccountNumber(ReadingFile, Reads, C1)) {
		OfferinClient(C1);

		cout << "\nAre you sure you want Delete this client (Y/N): ";
		cin >> OR;

		if (OR == 'y' || OR == 'Y') {
			DecisiontoDelete(ReadingFile, Reads);
			SaveCleintsDataToFile(ReadingFile);

			ReadingFile = LoadCleintsDataFromFile();

			cout << "\nClient Deleted Successfully." << endl;
			return true;
		}
	}

	else {
		cout << "\nClient with Account Number (" << Reads << ") is Not Found!" << endl;
		return false;
	}
}

void ShowDeleteClientScreen() {
	cout << "\n-----------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n-----------------------------------\n";

	vector <stClient> ReadingFile = LoadCleintsDataFromFile();
	string Reads = ReadAccoutNum();

	PrintDeleteClient(ReadingFile, Reads);
}
// Delete Client 3 }

// Update Client 4 {
stClient UpdateData(string Reads) {
	stClient C1;

	C1.AccoutNumber = Reads;
	cout << "\n\nEnter Pin Code? ";
	getline(cin >> ws, C1.PinCode);
	cout << "Enter Name? ";
	getline(cin, C1.Name);
	cout << "Enter Phone? ";
	getline(cin, C1.Phone);
	cout << "Enter Accout Balance? ";
	cin >> C1.AccoutBalance;

	return C1;
}

bool PrintUpdateClient(vector <stClient>& ReadingFile, string Reads) {
	char OR = 'N';
	stClient Client;

	if (FindClientByAccountNumber(ReadingFile, Reads, Client)) {

		OfferinClient(Client);

		cout << "\nAre you sure you want Update this client (Y/N): ";
		cin >> OR;

		if (OR == 'y' || OR == 'Y') {

			for (stClient& C1 : ReadingFile) {
				if (C1.AccoutNumber == Reads) {

					C1 = UpdateData(Reads);
					break;
				}
			}

			SaveCleintsDataToFile(ReadingFile);

			cout << "\nClient Update Successfully." << endl;
			return true;
		}
	}

	else {
		cout << "\nClient with Account Number (" << Reads << ") is Not Found!" << endl;
		return false;
	}
}

void ShowUpdateClientScreen() {
	cout << "\n-----------------------------------\n";
	cout << "\tUpdate Client Screen";
	cout << "\n-----------------------------------\n";

	vector <stClient> ReadingFile = LoadCleintsDataFromFile();
	string Reads = ReadAccoutNum();

	PrintUpdateClient(ReadingFile, Reads);
}
// Update Client 4 {

// Find Client 5 {

void ShowFindClientScreen() {
	cout << "\n-----------------------------------\n";
	cout << "\tFind Client Screen";
	cout << "\n-----------------------------------\n";

	vector <stClient> ReadingFile = LoadCleintsDataFromFile();
	string Reads = ReadAccoutNum();
	stClient C1;

	if (FindClientByAccountNumber(ReadingFile, Reads, C1)) {

		OfferinClient(C1);
	}

	else {
		cout << "\nClient with Account Number [" << Reads << "] is Not Found!\n\n" << endl;
	}

}

// Find Client 5 }

void ShowEndScreen() {
	cout << "\n-----------------------------------\n";
	cout << "\tProgram Ends :-)";
	cout << "\n-----------------------------------\n";
}

short ReadNumber() {
	short num = 0;

	cout << "Choose what do you want to do? [1 to 6]: ";
	cin >> num;

	return num;
}

void GoBackToMainMenue() {
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue();
}

void PrintSelection(enClient Client) {

	switch (Client) {
	case enClient::ShowClient: {
		system("cls");
		PrintShowClient();
		GoBackToMainMenue();
		break;
	}

	case enClient::AddClient: {
		system("cls");
		ShowAddNewClientsScreen();
		GoBackToMainMenue();
		break;
	}

	case enClient::DeleteClient: {
		system("cls");
		ShowDeleteClientScreen();
		GoBackToMainMenue();
		break;
	}

	case enClient::UpDateClient: {
		system("cls");
		ShowUpdateClientScreen();
		GoBackToMainMenue();
		break;
	}

	case enClient::FindClient: {
		system("cls");
		ShowFindClientScreen();
		GoBackToMainMenue();
		break;
	}

	case enClient::ExitP: {
		system("cls");
		ShowEndScreen();
		break;
	}

	}
}

void ShowMainMenue() {
	system("cls");
	cout << "=================================================\n";
	cout << "\t\t" << "Main Menue Screen" << endl;
	cout << "=================================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Exit.\n";
	cout << "=================================================" << endl;

	PrintSelection((enClient)ReadNumber());
}

int main() {

	ShowMainMenue();

	/*
	A10#//#6543#//#Mohammed 2#//#4785219#//#320
	A11#//#6543#//#Mahr 1#//#4785219#//#320
	A12#//#6543#//#batota#//#478519#//#320
	*/
	return 0;
}