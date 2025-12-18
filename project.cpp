#include <iostream>
#include <fstream>
#include <string>
#include <stdlib.h>


using namespace std;

void mainmenu();
void dashboard();


bool login() {
    string username, password, dbusername, dbpassword;
    bool status = false;
    do{        
        cout<<"masukan username : ";
        cin>>username;
        cout<<"masukan password : ";
        cin>>password;

        ifstream file("daftar_nama_password.txt");
        while(file >> dbusername >> dbpassword) {
            if(username == dbusername && password == dbpassword){
                status = true;
                break;
            } 
        }

        if(!status){
            cout<<"== nama atau password tidak sesuai =="<<endl;
        }
        
    } while(!status);

    return status;

}



void registerUser(){
    string username, password, password2; 

    cout<<"masukan username : ";
    cin>>username;
    
    do {
        cout<<"masukan password : ";
        cin>>password;
        cout<<"confirm password : ";
        cin>>password2;

        if(password != password2){
            cout<<"==  password gacocok woi  =="<<endl;
        }
    } while (password != password2);
    
    cout<<endl;
    cout<<"== REGISTER BERHASIL ==";
    cout<<endl;


    ofstream file("daftar_nama_password.txt", ios::app);
    if(!file.is_open()) {
    cout << "Gagal membuka file! Path salah atau file terkunci." << endl;
    return;
    }
    file << username << " " << password << endl;
    file.close(); 
}


void dashboard() {
    cout<<"login berhasil"<<endl;
}





void mainmenu(){
    int pilihan;
    bool status = false;

    while (!status) {
        cout<<"[1] Login \n[2] Register \n[3] Exit"<<endl;
        cout<<"masukan pilihan : ";
        cin>>pilihan;

        if(pilihan == 1){
            status = login();
        }
        if(pilihan == 2){
            registerUser();
        }
        if(pilihan == 3){
            exit(0);
        }

    }

    dashboard();
}


int main() {
    cout<<"==== SELAMAT DATA DI RENTAL PS BAROKAH ===="<<endl;
    cout<<endl;
    mainmenu();
}




