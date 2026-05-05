#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <vector>

using namespace std;

map<string, vector<string>> emergency_directory = {
    {"Batangas", {
        "Mayor's Action Center: 723-1511",
        "CSWD: 723-2208",
        "LTO Batangas City: 740-9738",
        "PH Red Cross: 723-3027",
        "PNP: 723-2030",
        "BFP: 425-7163",
        "CDRRMO: 702-3902",
        "Nazareth Hospital: 723-4144"
    }},
    {"Bauan", {
        "MDRRMO: 0917-837-7608",
        "PNP: 0916-462-0308",
        "Fire Station: 0918-499-3839",
        "Doctors General Hospital: 727-4019",
        "Coastguard Substation: 0977-011-4443"  
    }},
    {"San Pascual", {
        "MDRRMC: 0928-521-5113",
        "Fire Station: 0947-893-7133",
        "Saint Pascal De Baylon Hospital: 0930-812-6080",
        "Red Cross: 0917-773-4912"   
    }},
    {"San Jose", {
        "MDRRMO: 043-786-0816",
        "PNP: 0956-476-3867",
        "PH Red Cross: 0922-863-5122",
        "District Hospital: 047-741-5456"  
    }},
    {"Sto.Tomas", {
        "Emergency Operation Center: 0917-814-3657",
        "Red Cross: 0930-358-3051",
        "PNP: 0998-598-5706"    
    }}
};

string filename = "hotline.txt";

void load_from_file() {
    ifstream file(filename);

    if (!file.is_open()) {
        return;
    }

    string place, hotline;

    while(getline(file, place)) {
        getline(file,hotline);

        if (!place.empty() && !hotline.empty()) {
            emergency_directory[place].push_back(hotline);
        }
    }
    file.close();
}

void save_file(string place, string hotline) {
    ofstream file(filename, ios::app);

    file << place << endl;
    file << hotline << endl;

    file.close();
}

void add_contact() {
    string place, hotline;

    cin.ignore();
    cout << "\nEnter Place: ";
    getline(cin, place);

    cout << "Enter Hotline: ";
    getline(cin, hotline);
    

    emergency_directory[place].push_back(hotline);
    save_file(place,hotline);

    cout << "Contact added successfully!\n";
}

void search_place() {
    string place;

    cin.ignore();
    cout << "\nEnter place to search: ";
    getline(cin, place); 
    if (emergency_directory.find(place) != emergency_directory.end()) {
        cout << "\nHotline in " << place << ":\n";
        for (string h : emergency_directory[place]) {
            cout << "-" << h << endl;
        }
    } else {
        cout << "Place not found. \n";
    }
} 

void view_all() {
    cout << "\n ===== ALL EMERGENCY CONTACT =====\n";

    for (auto &entry : emergency_directory) {
        cout << "\n" << entry.first << "\n";
        for (string h: entry.second) {
            cout << "-" << h << endl;
        }
    }
}

int main() {
    load_from_file();
    int choice;

    while (true) {
        cout << "\n============================\n";
        cout << " QUICKAID EMERGENCY HOTLINE ";
        cout << "\n============================\n";
        cout << "\n1. Add Contact \n";
        cout << "2. Search Place \n";
        cout << "3. View All Contact \n";
        cout << "4. Exit\n "; 
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
            case 1: add_contact(); break;
            case 2: search_place(); break;
            case 3: view_all(); break;
            case 4:
                cout << "Exiting.....\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}


