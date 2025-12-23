#include <iostream>
#include <fstream>
#include <string>
#include <stdlib.h>


using namespace std;

void mainmenu();
void dashboard();
void loadBarang();
void saveBarang();
void garis();
void tampilBarang();
void sewaBarang();
void kembaliBarang();
void menuUtama();



string kode[20];
string namaBarang[20];
int stok[20];
int stokMax[20];
int jumlah;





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
    loadBarang();
    menuUtama();
    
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







// ================= FILE =================
void loadBarang()
{
    ifstream file("barang.txt");
    jumlah = 0;

    while (file >> kode[jumlah]
                >> namaBarang[jumlah]
                >> stok[jumlah]
                >> stokMax[jumlah])
    {
        jumlah++;
    }
    file.close();
}

void saveBarang()
{
    ofstream file("barang.txt");
    for (int i = 0; i < jumlah; i++)
    {
        file << kode[i] << " "
             << namaBarang[i] << " "
             << stok[i] << " "
             << stokMax[i] << endl;
    }
    file.close();
}

// ================= TAMPILAN =================
void garis()
{
    cout << "============================================\n";
}

void tampilBarang()
{
    garis();
    cout << "KODE   NAMA        STOK   MAX   STATUS\n";
    garis();

    for (int i = 0; i < jumlah; i++)
    {
        cout << kode[i] << "    "
             << namaBarang[i] << "      "
             << stok[i] << "     "
             << stokMax[i] << "    "
             << (stok[i] > 0 ? "READY" : "HABIS")
             << endl;
    }
    garis();
}

// ================= PROSES =================
void sewaBarang()
{
    string inputKode, nama;
    int jam;

    tampilBarang();
    cout << "Masukan KODE BARANG : ";
    cin >> inputKode;

    for (int i = 0; i < jumlah; i++)
    {
        if (kode[i] == inputKode)
        {
            if (stok[i] <= 0)
            {
                cout << "Stok HABIS!\n";
                return;
            }

            cout << "Durasi sewa (1 - 12 jam): ";
            cin >> jam;
            if (jam < 1 || jam > 12)
            {
                cout << "Durasi tidak valid!\n";
                return;
            }

            cout << "Atas nama : ";
            cin >> nama;

            stok[i]--;
            saveBarang();

            string namaFile = "struk_" + nama + ".txt";
            ofstream struk(namaFile.c_str());

            struk << "========== STRUK SEWA ==========\n";
            struk << "Nama   : " << nama << endl;
            struk << "Kode   : " << kode[i] << endl;
            struk << "Barang : " << namaBarang[i] << endl;
            struk << "Durasi : " << jam << " jam\n";
            struk << "Sisa   : " << stok[i] << endl;
            struk << "================================\n";

            struk.close();

            cout << "Sewa berhasil!\n";
            cout << "Struk dibuat: " << namaFile << endl;
            return;
        }
    }

    cout << "Kode barang tidak ditemukan!\n";
}

void kembaliBarang()
{
    string inputKode;

    tampilBarang();
    cout << "Masukan KODE BARANG kembali : ";
    cin >> inputKode;

    for (int i = 0; i < jumlah; i++)
    {
        if (kode[i] == inputKode)
        {
            if (stok[i] >= stokMax[i])
            {
                cout << "Stok sudah penuh!\n";
                return;
            }

            stok[i]++;
            saveBarang();

            cout << "Barang berhasil dikembalikan.\n";
            cout << "Stok sekarang : " << stok[i] << endl;
            return;
        }
    }

    cout << "Kode barang tidak ditemukan!\n";
}

// ================= MENU =================
void menuUtama()
{
    int menu;
    do
    {
        cout << "\n=== MENU UTAMA ===\n";
        cout << "1. Sewa\n";
        cout << "2. Kembali\n";
        cout << "3. Keluar\n";
        cout << "Pilih : ";
        cin >> menu;

        if (menu == 1)
            sewaBarang();
        else if (menu == 2)
            kembaliBarang();
        else if (menu == 3)
            cout << "Program selesai.\n";
        else
            cout << "Menu salah!\n";

    } while (menu != 3);
}



