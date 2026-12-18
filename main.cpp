#include <iostream>
#include <fstream>
using namespace std;

const int FLOORS = 3;
const int ROOMS = 5;
const int CAP = 2;
const int MAX_S = 30;
const int MAX_C = 50;

int hostelFee = 15000;
int messRate = 300;
int roomCount[FLOORS][ROOMS];

int sReg[MAX_S];
char sName[MAX_S][40];
char sPhone[MAX_S][15];
int sFloor[MAX_S];
int sRoom[MAX_S];
int sFeePaid[MAX_S];
int sMessDays[MAX_S];
int sCount = 0;

int cId[MAX_C];
int cReg[MAX_C];
char cText[MAX_C][100];
int cStatus[MAX_C];
int cCount = 0;
int readInt(){

    int x;
    while(!(cin>>x)){

        cin.clear();
        cin.ignore(1000, '\n');
        cout<<"INVALID input, enter a number :";
    }
    cin.ignore(1000, '\n');
    return x;
}

void readLine(char buff[], int size ){

    cin.getline(buff, size);
    if (cin.fail()){

        cin.clear();
        cin.ignore(1000, '\n');
    }

}

bool same(const char a[] , const char b[]){
    int i = 0;
    while(a[i] !='\0' && a[i] == b[i]) i++;
    return a[i] == b[i];
}

void copyText(char dest[], const char src[]){

    int i = 0;
    for(; src[i] !=  '\0'; i++) dest[i] = src[i];
    dest[i] ='\0';
    
}

void loadData(){
    ifstream fr("rates.txt");
    if (fr) fr>>hostelFee>>messRate;
fr .close();
for(int f =0;  f< FLOORS; f++)
for (int r = 0; r <ROOMS; r++)
roomCount[f][r] = 0;
ifstream fs("students.txt");
while (fs && sCount <MAX_S && fs >> sReg[sCount]){
    fs.ignore();
    fs.getline(sName[sCount],40);
    fs.getline(sPhone[sCount],15);
    fs>>sFloor[sCount]>>sRoom[sCount]>>sFeePaid[sCount]>>sMessDays[cCount];
    roomCount[sFloor[sCount]][sRoom[sCount]]++;
sCount++;
}

fs.close();
ifstream fc("complaints.txt");
while(fc && cCount < MAX_C &&fc >> cId[cCount] >> cReg[cCount] >>cStatus[cCount]){ 
    fc.ignore();
    fc.getline(cText[cCount] , 100);
    cCount++;
}
fc.close();
}

void saveStudents(){
    ofstream fout("students.txt");
    for(int i = 0; i < sCount; i++){
        fout <<sReg[i]<<endl<<sName[i]<<endl<<sPhone[i]<<endl;
        fout<<sFloor[i]<<" "<<sRoom[i]<<"  "<<sFeePaid[i]<<" "<<sMessDays[i]<<endl;

    }
    fout.close();
}

void saveComplaints(){
    ofstream fout("complaints.txt");
    for(int i = 0; i<cCount; i++)
    fout<<cId[i]<<" "<<cReg[i]<<" "<<cStatus[i]<<endl<<cText[i]<<endl;
    fout.close();
}

// recursive rearch , returns index or -1
int findStudent(int reg[], int n , int key){
    if(n==0)
    return -1;
    if (reg[n-1] == key)
    return n-1;
    return findStudent(reg, n-1, key);
}

void calcBill(int i, int&mess, int&total){

    mess = sMessDays[i] * messRate;
    total = mess;

    if(sFeePaid[i] == 0){
        total +=hostelFee;
    }
}    

    
int roomNo(int f, int r){

    return (f + 1) * 100 + r + 1;
}    

void showRooms(int map[][ROOMS]){
    
    cout << "\n--- Room Map (students/" << CAP << ") ---\n";

    for (int f = 0; f < FLOORS; f++){
        cout << "Floor " << f + 1 << ": ";

        for (int r = 0; r < ROOMS; r++) {
            cout << roomNo(f, r) << "[" << map[f][r] << "] ";
        }
        cout << endl;
    }
}

void showStudent(int i) {

    cout << sReg[i] << " | " << sName[i] << " | " << sPhone[i]
         << " | Room " << roomNo(sFloor[i], sRoom[i])
         << " | Fee: " << (sFeePaid[i] ? "Paid" : "Unpaid") << " | Mess days: " << sMessDays[i] << endl;
}

void addStudent(int* count)
{
    if(*count == MAX_S){
        cout<< "Hostel is full\n";
        return;
    }
    int i = *count;
    cout<< "Enter Registration No. ";
    sReg[i] = readInt();

    if(sReg[i] <= 0 || findStudent(sReg, *count, sReg[i]) != -1){ 
        cout << "Invalid or already added.\n"; return;
    }

    cout << "Enter name: "; readLine(sName[i], 40);
    cout << "Enter phone: "; readLine(sPhone[i], 15);
    showRooms(roomCount);
    cout << "Enter room number (e.g. 101): ";

    int no = readInt();
    int f = no / 100 - 1, r = no % 100 - 1;

    if (f < 0 || f >= FLOORS || r < 0 || r >= ROOMS){
         cout << "Invalid room.\n"; return;
        }
    if (roomCount[f][r] == CAP){
         cout << "Room is full.\n"; return; 
        }
        
    sFloor[i] = f;
    sRoom[i] = r;
    sFeePaid[i] = 0;
    sMessDays[i] = 0;
    roomCount[f][r]++;
    (*count)++;
    saveStudents();
    cout << sName[i] << " allotted room " << no << endl;
 
}

void removeStudent(int* count){
    cout << "Enter Registration No. ";
    int idx = findStudent(sReg, *count, readInt());

    if (idx == -1){ 
        cout << "Student not found.\n"; return;
    }

    int mess, total;
    calcBill(idx, mess, total);

    if (total > 0){
         cout << "Student has dues of Rs " << total << ". Clear dues first.\n"; return;
        }

    roomCount[sFloor[idx]][sRoom[idx]]--;

    for(int i = idx; i < *count - 1; i++){
        sReg[i] = sReg[i + 1];
        copyText(sName[i], sName[i + 1]);
        copyText(sPhone[i], sPhone[i + 1]);
        sFloor[i] = sFloor[i + 1];
        sRoom[i] = sRoom[i + 1];
        sFeePaid[i] = sFeePaid[i + 1];
        sMessDays[i] = sMessDays[i + 1];
    }

    (*count)--;
    saveStudents();
    cout << "Student removed and room vacated.\n";
}

bool login(const char correct[]){
    char pass[20];
    cout << "Enter password: "; readLine(pass, 20);

    if (!same(pass, correct)){
        cout << "Wrong password.\n";
        return false;
    }
    return true;
}

void adminMenu(){

    if (!login("admin123"))
     return;

    int ch;
    do {
        cout << "\n--- Admin Menu ---\n1. Add student\n2. Remove student\n3. Room map\n4. Fee defaulters\n5. Change fee and mess rate\n0. Logout\nChoice: ";
        ch = readInt();

        switch (ch) {
        case 1: addStudent(&sCount);
         break;
        case 2: removeStudent(&sCount);
         break;
        case 3: showRooms(roomCount);
         break;
        case 4: {
            bool any = false;
            for (int i = 0; i < sCount; i++)
                if (sFeePaid[i] == 0) {
                    showStudent(i);
                    any = true;
                }
            if (!any) cout << "No defaulters.\n";
            break;
        }
        case 5: {
            cout << "Hostel fee (current Rs " << hostelFee << "): ";

            int fee = readInt();
            cout << "Mess rate per day (current Rs " << messRate << "): ";

            int rate = readInt();

            if (fee <= 0 || rate <= 0){
                 cout << "Invalid values.\n";
                  break;
                }

            hostelFee = fee;
            messRate = rate;

            ofstream fout("rates.txt");
            
            fout << hostelFee << " " << messRate;
            fout.close();
            cout << "Rates updated.\n";
            break;
        }
        case 0: break;
        default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
}
void wardenMenu() {
    if (!login("warden123")) return;

    int choice;
    do {
        cout << "\n--- Warden Menu ---\n";
        cout << "1. View complaints\n";
        cout << "2. Resolve complaint\n";
        cout << "3. Add mess days\n";
        cout << "4. All students\n";
        cout << "0. Logout\n";
        cout << "Choice: ";
        choice = readInt();

        if (choice == 1) {
            bool found = false;
            for (int i = 0; i < cCount; i++) {
                if (cStatus[i] == 0) {
                    int idx = findStudent(sReg, sCount, cReg[i]);
                    cout << "#" << cId[i] << " | Reg " << cReg[i];
                    if (idx != -1) {
                        cout << " | Room " << roomNo(sFloor[idx], sRoom[idx]);
                    }
                    cout << " | " << cText[i] << endl;
                    found = true;
                }
            }
            if (!found) {
                cout << "No pending complaints.\n";
            }
        }
        else if (choice == 2) {
            cout << "Enter complaint number: ";
            int compId = readInt();
            bool resolved = false;

            for (int i = 0; i < cCount; i++) {
                if (cId[i] == compId && cStatus[i] == 0) {
                    cStatus[i] = 1;
                    resolved = true;
                }
            }

            if (resolved) {
                saveComplaints();
                cout << "Complaint resolved.\n";
            } else {
                cout << "Complaint not found.\n";
            }
        }
        else if (choice == 3) {
            cout << "Enter registration no: ";
            int regNo = readInt();
            int idx = findStudent(sReg, sCount, regNo);

            if (idx == -1) {
                cout << "Student not found.\n";
            } else {
                cout << "Number of days ate in mess: ";
                int days = readInt();

                if (days > 0 && days <= 31) {
                    sMessDays[idx] = sMessDays[idx] + days;
                    saveStudents();
                    cout << "Mess days updated. Total: " << sMessDays[idx] << endl;
                } else {
                    cout << "Invalid days.\n";
                }
            }
        }
        else if (choice == 4) {
            if (sCount == 0) {
                cout << "No students.\n";
            }
            for (int i = 0; i < sCount; i++) {
                showStudent(i);
            }
        }
        else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}       
    void myRoom(int s) {
    cout << "Room " << roomNo(sFloor[s], sRoom[s]) << ", Floor " << sFloor[s] + 1 << endl;
    bool alone = true;
    for (int i = 0; i < sCount; i++)
        if (i != s && sFloor[i] == sFloor[s] && sRoom[i] == sRoom[s]) {
            cout << "Roommate: " << sName[i] << " (" << sPhone[i] << ")\n";
            alone = false;
        }
    if (alone) cout << "No roommate yet.\n";
}

void payBill(int s)  
{
    int mess, total;
    
    calcBill(s, mess, total);
    
              if (total == 0) { cout << "No dues.\n"; return; }
    
    cout << "Pay Rs " << total << " now? (1 = Yes, 0 = No): ";
    
          if (readInt() != 1) return;
    
    ofstream fout("receipts.txt", ios::app);
    
   fout << "Reg " << sReg[s] << " | " << sName[s] << " | Paid Rs " << total << endl;
    
       fout.close();
    
         sFeePaid[s] = 1;
    
             sMessDays[s] = 0;
    
        saveStudents();
    
     cout << "Payment done. Receipt saved.\n";
}
      void studentMenu()
 {
    cout << "Enter registration no: ";

    int s = findStudent(sReg, sCount, readInt());

    char phone[15];

    cout << "Enter phone: "; readLine(phone, 15);

    if (s == -1 || !same(sPhone[s], phone)) { cout << "Invalid login.\n"; return; }

    int ch;

    do
     {
        cout << "\n--- Welcome " << sName[s] << " ---\n1. My room\n2. My bill\n3. Pay bill\n4. Register complaint\n5. My complaints\n0. Logout\nChoice: ";

        ch = readInt();

        switch (ch)
         {
        case 1: myRoom(s); break;

        case 2:
         {
            int mess, total;

            calcBill(s, mess, total);

               if (sFeePaid[s]) cout << "Hostel fee: Paid";

            else cout << "Hostel fee: Rs " << hostelFee;

            cout << "\nMess bill: " << sMessDays[s] << " days x Rs " << messRate << " = Rs " << mess;

            cout << "\nTotal due: Rs " << total << endl;

            break;
        }

        case 3: payBill(s); break;

        case 4:

               if (cCount == MAX_C) { cout << "Complaint box full.\n"; break; }

              cId[cCount] = (cCount == 0) ? 1 : cId[cCount - 1] + 1;

            cReg[cCount] = sReg[s];

            cStatus[cCount] = 0;

            cout << "Write your complaint: "; readLine(cText[cCount], 100);

               cCount++;

            saveComplaints();

            cout << "Complaint registered.\n";

            break;

        case 5:

            for (int i = 0; i < cCount; i++)

                if (cReg[i] == sReg[s])

                    cout << "#" << cId[i] << " " << cText[i] << " - " << (cStatus[i] ? "Resolved" : "Pending") << endl;
            break;

        case 0: break;

        default: cout << "Invalid choice.\n";

        }

    } 
    while (ch != 0);
}
int main()
 {
    loadData();

    int choice;
    do 
    {
        cout << "\n===== University Hostel Management System =====\n1. Admin\n2. Warden\n3. Student\n0. Exit\nChoice: ";
        choice = readInt();

        switch (choice)
         {
        case 1: adminMenu(); break;

        case 2: wardenMenu(); break;

        case 3: studentMenu(); break;

        case 0: cout << "Goodbye!\n"; break;

        default: cout << "Invalid choice.\n";

        }

    }
     while (choice != 0);

    return 0;
    
}

