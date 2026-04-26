#include<iostream>
#include<string>
#include<iomanip>
#include<conio.h>
#include<fstream>
#include<vector>
#include<limits>
#include<stdlib.h>
using namespace std;
//the below functions are for login of new and old user
struct loginnew{
	string username,password;
};
struct loginold{
	string username,password;
}; 
char pass[20];
loginnew x;
loginold y;
bool check();
bool olduser() {
    bool control = true;
        cout << "Enter your username: ";
        cin >> x.username;
        char arraypass[20];int i;
        cout << "Enter your password: ";
        for (i = 0; i < 20; i++) {
            arraypass[i] = getch();
            cout << "*";
            if (arraypass[i] == 13) {
                break;
            }
        }
        arraypass[++i]='\0';
        x.password = arraypass;
 		ofstream output("temp.txt");
		output << x.username <<" "<< x.password <<endl;
		bool match=check();   
		return match;    
    }

void newuser(){
	//This section confirms password intake for admin
	static int size; int i;
	cout<<"Enter your username(no spaces): ";
	cin>>x.username;
	cout<<"Enter your password(min 8 charachters): ";
	for(i=0;i<20;i++){
		pass[i]=getch();
		cout<<"*";
		if (pass[i]==13 && i>=8){
			size=i;
			break;	
		}
		if (pass[i]==13 && i<8){
			cout<<"\nPlz Re-Enter a valid password: "<<endl;
			i=0;
		}
	}
	pass[++i]='\0';
	x.password=pass;
	ofstream passwordsfile;
	passwordsfile.open("passwords.txt",ios::app);
	passwordsfile<<x.username<<" "<<x.password<<endl;
	//passwordsfile<<"Username \t\t"<<"Passwords"<<endl;
	cout<<"\n Successfully created an account now u can login."<<endl;
}
bool check(){
	ifstream passwordsfile("passwords.txt");
	ifstream temp("temp.txt");
    bool match = false;
	while (temp >> x.username >> x.password) {
		while(passwordsfile >> y.username >> y.password){
            if (x.username == y.username  && x.password == y.password ) {
                match = true;
                break;
            }
        }
	}
        passwordsfile.close();
       return match;
}
void Displaymenu(){
	cout<<"\t\tPharmacy Managment System Menu: "<<endl;
	cout<<"\t\t1.Admin Signup"<<endl;
	cout<<"\t\t2.Admin Login"<<endl;
	cout<<"\t\t3.Customer"<<endl;
	cout<<"\t\t4.Exit"<<endl;
}

//the below design shows
void design(){
	cout<<"\t\t******************************************************************************************"<<endl;
	cout<<"\t\t*                                                                                        *"<<endl;
	cout<<"\t\t*     _        _   _        _   __               _        _   _   _       _      ___     *"<<endl;
	cout<<"\t\t*    |_| |__| |_| |_| |\\/| |_| |    \\ /    |\\/| |_| |\\ | |_| |_  |_ |\\/| |_ |\\ |  |      *"<<endl;
	cout<<"\t\t*    |   |  | | | |\\  |  | | | |__   |     |  | | | | \\| | | |_| |_ |  | |_ | \\|  |      *"<<endl;
	cout<<"\t\t*                                                                                        *"<<endl;
	cout<<"\t\t*                                    _       _  ___  _                                   *"<<endl;
	cout<<"\t\t*                                   |_  \\ / |_   |  |_ |\\/|                              *"<<endl;
	cout<<"\t\t*                                    _|  |   _|  |  |_ |  |                              *"<<endl;
	cout<<"\t\t*                                                                                        *"<<endl;
	cout<<"\t\t*                                                                                        *"<<endl;
	cout<<"\t\t*                                                                                        *"<<endl;
	cout<<"\t\t*                                                                                        *"<<endl;
	cout<<"\t\t*                                                                                        *"<<endl;
	cout<<"\t\t*                                                                                        *"<<endl;
	cout<<"\t\t******************************************************************************************"<<endl;
}

//*********************************************************** The code below is for customer so that he can buy medicine
struct Medicine {
    string name;
    int quantity;
    double price;
};

string trim(const string& str) {
    size_t first = str.find_first_not_of(' ');
    if (first == string::npos) return ""; // No content
    size_t last = str.find_last_not_of(' ');
    return str.substr(first, (last - first + 1));
}

// Function to convert string to lower case
string toLower(const string& str) {
    string lowerStr = str;
    for (size_t i = 0; i < lowerStr.length(); ++i) {
        lowerStr[i] = tolower(lowerStr[i]);
    }
    return lowerStr;
}
//******************************************************  Start of Admin menu
struct pharmacy {
    string name;
    int quantity;
    double price;

    pharmacy() {}
    pharmacy(string n, int q, double p) : name(n), quantity(q), price(p) {}
};

vector<pharmacy> medicine;
const string FILE_PATH = "medicines.txt";

void loadMedicines() {
    ifstream inFile(FILE_PATH);
    if (!inFile) {
        cerr << "Warning: Could not open " << FILE_PATH << " for reading." << endl;
        return;
    }

    medicine.clear();
    string name;
    int quantity;
    double price;

    while (inFile >> name >> quantity >> price) {
        medicine.push_back(pharmacy(name, quantity, price));
    }

    inFile.close();
}

void saveMedicines() {
    ofstream outFile(FILE_PATH);
    if (!outFile) {
        cerr << "Error: Could not open " << FILE_PATH << " for writing." << endl;
        return;
    }

    for (const auto &med : medicine) {
        outFile << med.name << " " << med.quantity << " " << med.price << endl;
    }

    outFile.close();
    cout << "Data saved successfully to " << FILE_PATH << endl;
}

void addVal() {
    int choice;
    do {
        pharmacy phar;
        cout << "Name of Medicine(without space): ";
        cin >> phar.name;
        cout << "Quantity: ";
        cin >> phar.quantity;
        cout << "Price: ";
        cin >> phar.price;

        medicine.push_back(phar);
        cout << "Medicine added successfully!" << endl;
        cout << "Enter 0 to Exit OR 1 to Continue: ";
        cin >> choice;

    } while (choice == 1);

    saveMedicines();
}

void search() {
    string name;
    cout << "Enter Name of Medicine to Search(without space): ";
    cin >> name;

    bool found = false;
    for (const auto &med : medicine) {
        if (med.name == name) {
            found = true;
            cout << "Name: " << med.name << endl;
            cout << "Quantity: " << med.quantity << endl;
            cout << "Price: " << med.price << endl;
        }
    }

    if (!found) {
        cout << "Medicine not found!" << endl;
    }
}

void deleteEntry() {
    string name;
    cout << "Enter Name of Medicine to Delete(without spaces): ";
    cin >> name;

    bool found = false;
    for (int i = 0; i < medicine.size(); i++) {
        if (medicine[i].name == name) {
            // Remove the medicine at index i
            for (int j = i; j < medicine.size() - 1; j++) {
                medicine[j] = medicine[j + 1]; // Shift all elements after i one position left
            }
            medicine.pop_back(); // Remove the last element after shifting
            cout << "Medicine deleted successfully!" << endl;
            saveMedicines(); // Save the updated data to the file
            found = true;
            break; // Exit the loop after deleting the medicine
        }
    }

    if (!found) {
        cout << "Medicine not found!" << endl;
    }
}


void show() {
    cout << "List of Medicines:" << endl;
    for (const auto &med : medicine) {
        cout << "Name: " << med.name << ", Quantity: " << med.quantity << ", Price: " << med.price << endl;
    }
}

//Start of main function
int main(){
	design();
	system("pause");
		char input;
	do {
		system("CLS");
		Displaymenu();
		cout<<"Select an option: ";
		cin>>input;
		switch (input){
			case '1':{
					system("CLS");
					newuser();
					system("pause");
				break;
			}
			case '2':{
				system("CLS");
					if (olduser()){
						loadMedicines();

							        int val;
							    do {
							        system("CLS");
//***********************************************	 the below program is the Admin menu *******************************************
							        cout << "\n----------ADMIN MENU----------" << endl;
							        cout << "1. Add Medicine" << endl;
							        cout << "2. Search Medicine" << endl;
							        cout << "3. Delete Medicine" << endl;
							        cout << "4. Show All Medicines" << endl;
							        cout << "5. Exit" << endl;
							        cout << "Type Here: ";
							        cin >> val;
							
							        switch (val) {
							            case 1:
							            	system("CLS");
							                addVal();
							                system("pause");
							                break;
							            case 2:
							            	system("CLS");
							                search();
							                system("pause");
							                break;
							            case 3:
							            	system("CLS");
							                deleteEntry();
							                system("pause");
							                break;
							            case 4:
							            	system("CLS");
							                show();
							                system("pause");
							                break;
							            case 5:
							                break;
							            default:
							                cout << "Invalid Input!" << endl;
							        }
							    }while(val!=5);
							break;
						}
					else {
					cout<<"\nInvalid Credentials."<<endl;
					system("pause");
					break;
				}
			}
//******************************************  The below program is for the customer menu *********************************
			case '3':{
				system("CLS");
					ifstream inputFile;
	    inputFile.open("medicines.txt"); 
	    if (!inputFile) {
	        cerr << "Error opening file!" << endl;
	        return 1; // Exit if the file cannot be opened
	    }
	
	    Medicine medicines[100]; 
	    string medicineName;
	    int quantity;
	    double price;
	    int medicineCount = 0;
	
	    cout << "Available Medicines:" << endl;
	    cout << left << setw(20) << "Name" << setw(10) << "Quantity" << "Price" << endl;
	
	    while (inputFile >> medicineName >> quantity >> price) {
	        medicines[medicineCount].name = trim(medicineName); // Trim spaces
	        medicines[medicineCount].quantity = quantity;
	        medicines[medicineCount].price = price;
	        
	        cout << left << setw(20) << medicines[medicineCount].name << setw(10) << quantity << price << endl;
	        medicineCount++;
	    }
	
	    inputFile.close(); 
	
	    double totalBill = 0.0; 
	    int choice;
	
	    do {
	        cout << "\nMenu:" << endl;
	        cout << "1. Buy Medicine" << endl;
	        cout << "2. Exit" << endl;
	        cout << "Enter your choice: ";
	        
	        cin >> choice;
	
	        if (cin.fail()) {
	            cin.clear(); // Clear the error flag
	            cin.ignore(10000, '\n'); // Discard invalid input
	            cout << "Invalid input! Please enter a number." << endl;
	            continue; // Skip to the next iteration of the loop
	        }
	
	        switch (choice) {
	            case 1: {
	                cout << "\nEnter Medicine Name to Order: ";
	                cin.ignore(); 
	                getline(cin, medicineName); 
	                medicineName = trim(medicineName); // Trim spaces
	
	                bool found = false;
	                for (int i = 0; i < medicineCount; i++) {
	                    if (toLower(medicines[i].name) == toLower(medicineName)) { // Case insensitive comparison
	                        found = true;
	                        cout << "Enter Quantity: ";
	                        cin >> quantity;
	
	                        if (cin.fail()) {
	                            cin.clear(); // Clear the error flag
	                            cin.ignore(10000, '\n'); // Discard invalid input
	                            cout << "Invalid quantity! Please enter a number." << endl;
	                            continue; // Skip to the next iteration of the loop
	                        }
	
	                        if (quantity > medicines[i].quantity) {
	                            cout << "Insufficient quantity available!" << endl;
	                        } else {
	                            double totalAmount = quantity * medicines[i].price;
	                            totalBill += totalAmount;
	
	                            medicines[i].quantity -= quantity;
	
	                            cout << "\nOrder Summary:" << endl;
	                            cout << "Medicine Name: " << medicines[i].name << endl;
	                            cout << "Quantity: " << quantity << endl;
	                            cout << "Total Amount for this order: " << totalAmount << endl;
	                            cout << "Current Total Bill: " << totalBill << endl;
	                        }
	                        break;
	                    }
	                }
	                if (!found) {
	                    cout << "Medicine not found!" << endl;
	                }
	                break;
	            }
	            case 2:
	                cout << "Exiting the program." << endl;
	                break;
	            default:
	                cout << "Invalid choice! Please try again." << endl;
	        }
	    } while (choice != 2);
	
	    if (totalBill > 0) {
	    	system("CLS");
	        cout << "Final Total Bill: " << totalBill << endl;
	        cout<<"Pay in cash "<<endl;
	        system("pause");
	    } else {
	        cout << "No purchases made." << endl;
	        system("pause");
	    }
			
			break;
		}
				case '4':{
					return 0;
					break;
				}
				case 13:{
					break;
				}
				default: cout<<"Invalid choice try again."<<endl;
		system("pause");
		break;
		}
	}while(input !=4);
	return 0;
}
