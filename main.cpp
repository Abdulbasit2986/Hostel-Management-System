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