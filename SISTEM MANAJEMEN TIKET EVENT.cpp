#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <windows.h>
#include <cstdio>
using namespace std;

string encrypt(string pass){
    for(char &c : pass){
        c = c + 3; // geser karakter (Caesar cipher sederhana)
    }
    return pass;
}

// ================== WARNA ==================
void setColor(int c){ SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c); }

// ================== STRUCT ==================
struct Tiket{
    int id, jumlah, harga;
    string namaEvent, namaPembeli;
};

// ================== LINKED LIST ==================
struct Node{ Tiket data; Node* next; };

class LinkedList{
    Node* head;
public:
    LinkedList(){ head=NULL; }
    void tambah(Tiket t){
        Node* n=new Node{t,NULL};
        if(!head) head=n;
        else{ Node* tmp=head; while(tmp->next) tmp=tmp->next; tmp->next=n; }
    }
    void tampil(){
        setColor(11); cout<<"\n=== HISTORI ===\n"; setColor(7);
        Node* t=head;
        while(t){ cout<<t->data.id<<" - "<<t->data.namaPembeli<<endl; t=t->next; }
    }
};

// ================== STACK ==================
class Stack{
    Tiket data[100]; int top;
public:
    Stack(){ top=-1; }
    void push(Tiket t){ if(top<99) data[++top]=t; }
    Tiket pop(){ return data[top--]; }
    bool kosong(){ return top==-1; }
};

// ================== QUEUE ==================
class Queue{
    string data[100]; int f=0,r=-1;
public:
    void enqueue(string x){ if(r<99) data[++r]=x; }
    void tampil(){
        setColor(11); cout<<"\n=== ANTRIAN ===\n"; setColor(7);
        for(int i=f;i<=r;i++) cout<<data[i]<<endl;
    }
};

// ================== TREE ==================
struct TreeNode{ int id; TreeNode *l,*r; };

class BST{
public:
    TreeNode* root=NULL;
    TreeNode* insert(TreeNode* n,int id){
        if(!n) return new TreeNode{id,NULL,NULL};
        if(id<n->id) n->l=insert(n->l,id);
        else n->r=insert(n->r,id);
        return n;
    }
    void visual(TreeNode* n,int sp=0){
        if(!n) return;
        sp+=5;
        visual(n->r,sp);
        cout<<endl;
        for(int i=5;i<sp;i++) cout<<" ";
        cout<<n->id<<"\n";
        visual(n->l,sp);
    }
};

// ================== GRAPH ==================
class Graph{
    int adj[5][5]={
        {0,1,1,0,0},
        {1,0,1,1,0},
        {1,1,0,0,1},
        {0,1,0,0,1},
        {0,0,1,1,0}
    };
public:
    void tampil(){
        setColor(11); cout<<"\n=== GRAPH EVENT ===\n"; setColor(7);
        for(int i=0;i<5;i++){
            for(int j=0;j<5;j++) cout<<adj[i][j]<<" ";
            cout<<endl;
        }
    }
};

// ================== CLASS UTAMA ==================
class Sistem{
private:
    Tiket data[200];
    int n=0;

    LinkedList histori;
    Stack undo;
    Queue antrian;
    BST tree;
    Graph graph;

    string daftarEvent[5]={"Konser Musik","Seminar IT","Festival Kuliner","Pameran Seni","Workshop Coding"};
    int hargaEvent[5]={100000,75000,50000,60000,120000};
    int stokEvent[5]={50,40,60,30,25};

    int inputInt(string msg){
        int x;
        while(true){
            cout<<msg; cin>>x;
            if(cin.fail()){ cin.clear(); cin.ignore(1000,'\n'); cout<<"Harus angka!\n"; }
            else return x;
        }
    }

    string inputStr(string msg){
        string s; cout<<msg;
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        getline(cin,s); return s;
    }

    bool cekID(int id){
        for(int i=0;i<n;i++) if(data[i].id==id) return true;
        return false;
    }

public:
    // ===== TAMPIL EVENT =====
    void tampilEvent(){
        cout<<"\n====================================================\n";
        cout<<left<<setw(5)<<"No"<<setw(22)<<"Event"<<setw(12)<<"Harga"<<setw(8)<<"Stok\n";
        cout<<"====================================================\n";
        for(int i=0;i<5;i++){
            cout<<setw(5)<<i+1<<setw(22)<<daftarEvent[i]
                <<setw(12)<<hargaEvent[i]<<setw(8)<<stokEvent[i]<<endl;
        }
        cout<<"====================================================\n";
    }

    // ===== TAMBAH =====
    void tambah(){
        int id=inputInt("ID: ");
        if(cekID(id)){ cout<<"ID duplikat!\n"; return; }

        tampilEvent();
        int e=inputInt("Pilih event: ");
        int j=inputInt("Jumlah tiket: ");

        if(j>stokEvent[e-1]){ cout<<"Stok kurang!\n"; return; }

        Tiket t;
        t.id=id;
        t.namaEvent=daftarEvent[e-1];
        t.namaPembeli=inputStr("Nama: ");
        t.jumlah=j;
        t.harga=hargaEvent[e-1];

        stokEvent[e-1]-=j;

        data[n++]=t;
        histori.tambah(t);
        antrian.enqueue(t.namaPembeli);
        tree.root=tree.insert(tree.root,id);

        setColor(10); cout<<"Berhasil!\n"; setColor(7);
    }

    // ===== TAMPIL =====
    void tampil(){
        cout<<"\n=== DATA TIKET (Urut berdasarkan ID) ===\n";
        cout<<"\n==========================================================================\n";
        cout<<setw(5)<<"ID"<<setw(22)<<"Event"<<setw(18)<<"Nama"
            <<setw(10)<<"Jml"<<setw(12)<<"Harga"<<setw(12)<<"Total\n";
        cout<<"==========================================================================\n";
        for(int i=0;i<n;i++){
            cout<<setw(5)<<data[i].id<<setw(22)<<data[i].namaEvent
                <<setw(18)<<data[i].namaPembeli<<setw(10)<<data[i].jumlah
                <<setw(12)<<data[i].harga<<setw(12)<<data[i].jumlah*data[i].harga<<endl;
        }
    }

    // ===== UPDATE FLEKSIBEL =====
    void update(){
        int id=inputInt("ID update: ");
        for(int i=0;i<n;i++){
            if(data[i].id==id){
                cout<<"\n1.Event 2.Nama 3.Jumlah 4.Harga\nPilih: ";
                int p; cin>>p;

                if(p==1){
                    int old=-1;
                    for(int k=0;k<5;k++) if(daftarEvent[k]==data[i].namaEvent) old=k;
                    stokEvent[old]+=data[i].jumlah;

                    tampilEvent();
                    int e=inputInt("Event baru: ");
                    data[i].namaEvent=daftarEvent[e-1];
                    data[i].harga=hargaEvent[e-1];
                    stokEvent[e-1]-=data[i].jumlah;
                }
                else if(p==2){
                    data[i].namaPembeli=inputStr("Nama baru: ");
                }
                else if(p==3){
                    int idx=-1;
                    for(int k=0;k<5;k++) if(daftarEvent[k]==data[i].namaEvent) idx=k;

                    stokEvent[idx]+=data[i].jumlah;
                    int j=inputInt("Jumlah baru: ");
                    if(j>stokEvent[idx]){ cout<<"Stok kurang!\n"; stokEvent[idx]-=data[i].jumlah; return; }
                    data[i].jumlah=j;
                    stokEvent[idx]-=j;
                }
                else if(p==4){
                    data[i].harga=inputInt("Harga baru: ");
                }

                cout<<"Update berhasil!\n";
                return;
            }
        }
        cout<<"Data tidak ditemukan!\n";
    }

    // ===== HAPUS + UNDO =====
    void hapus(){
        int id=inputInt("ID hapus: ");
        for(int i=0;i<n;i++){
            if(data[i].id==id){
                undo.push(data[i]);

                int idx=-1;
                for(int k=0;k<5;k++) if(daftarEvent[k]==data[i].namaEvent) idx=k;
                stokEvent[idx]+=data[i].jumlah;

                for(int j=i;j<n-1;j++) data[j]=data[j+1];
                n--;

                cout<<"Terhapus!\n";
                return;
            }
        }
        cout<<"Tidak ditemukan\n";
    }

    void undoHapus(){
        if(!undo.kosong()){
            Tiket t=undo.pop();
            data[n++]=t;

            int idx=-1;
            for(int k=0;k<5;k++) if(daftarEvent[k]==t.namaEvent) idx=k;
            stokEvent[idx]-=t.jumlah;

            cout<<"Undo berhasil!\n";
        }
    }

    // ===== SEARCH =====
    int linear(int id){
        for(int i=0;i<n;i++) if(data[i].id==id) return i;
        return -1;
    }

    void bubble(){
    for(int i=0;i<n-1;i++)
        for(int j=0;j<n-i-1;j++)
            if(data[j].id>data[j+1].id)
                swap(data[j],data[j+1]);

    cout<<"\nData berhasil diurutkan berdasarkan ID (Ascending)!\n";
}

    int binary(int id){
        int l=0,r=n-1;
        while(l<=r){
            int m=(l+r)/2;
            if(data[m].id==id) return m;
            else if(id<data[m].id) r=m-1;
            else l=m+1;
        }
        return -1;
    }

    void cari(){
        int id=inputInt("Cari ID: ");
        int idx=linear(id);
        if(idx!=-1) cout<<"Ditemukan: "<<data[idx].namaPembeli<<endl;
        else cout<<"Tidak ditemukan\n";
    }

    // ===== FILE =====
    void simpan(){
    ofstream f("data.txt");

    for(int i=0;i<n;i++)
        f<<data[i].id<<"|"<<data[i].namaEvent<<"|"<<data[i].namaPembeli<<"|"<<data[i].jumlah<<"|"<<data[i].harga<<endl;

    f.close();

    setColor(10);
    cout<<"\nData berhasil disimpan ke file (data.txt)!\n";
    setColor(7);
}

    void load(){
    ifstream f("data.txt");

    // jika file tidak ada ? keluar
    if(!f.is_open()){
        cout << "File data tidak ditemukan, mulai dari kosong.\n";
        return;
    }

    string line;
    n = 0; // reset data agar tidak double

    while(getline(f, line)){
        if(line.empty()) continue;

        stringstream ss(line);
        string tmp;
        Tiket t;

        // ===== ID =====
        if(!getline(ss, tmp, '|')) continue;
        try {
            t.id = stoi(tmp);
        } catch(...) {
            continue; // skip kalau error
        }

        // ===== EVENT =====
        if(!getline(ss, t.namaEvent, '|')) continue;
        if(t.namaEvent.empty()) continue;

        // ===== NAMA =====
        if(!getline(ss, t.namaPembeli, '|')) continue;
        if(t.namaPembeli.empty()) continue;

        // ===== JUMLAH =====
        if(!getline(ss, tmp, '|')) continue;
        try {
            t.jumlah = stoi(tmp);
        } catch(...) {
            continue;
        }

        // ===== HARGA =====
        if(!getline(ss, tmp, '|')) continue;
        try {
            t.harga = stoi(tmp);
        } catch(...) {
            continue;
        }

        // ===== SIMPAN KE ARRAY =====
        if(n < 200){
            data[n++] = t;
        }

        // ===== UPDATE STRUKTUR DATA =====
        histori.tambah(t);
        antrian.enqueue(t.namaPembeli);
        tree.root = tree.insert(tree.root, t.id);
    }

    f.close();
}

    // ===== STRUKTUR =====
    void struktur(){
        histori.tampil();
        antrian.tampil();
        cout<<"\nTree:\n"; tree.visual(tree.root);
        graph.tampil();
    }
};

// ================== GANTIPASSWORD ==================
void gantiPassword(){
    string user, passBaru;

    cout << "\n=== GANTI PASSWORD ===\n";
    cout << "Masukkan username: ";
    cin >> user;

    ifstream f("user.txt");
    ofstream temp("temp.txt");

    string line, u, p, r;
    bool ditemukan = false;

    while(getline(f, line)){
        stringstream ss(line);
        getline(ss, u, '|');
        getline(ss, p, '|');
        getline(ss, r, '|');

        if(u == user){
            ditemukan = true;

            cout << "Password baru: ";
            cin >> passBaru;

            temp << u << "|" << encrypt(passBaru) << "|" << r << endl;
        }else{
            temp << line << endl;
        }
    }

    f.close();
    temp.close();

    remove("user.txt");
    rename("temp.txt", "user.txt");

    if(ditemukan){
        cout << "Password berhasil diubah!\n";
    }else{
        cout << "User tidak ditemukan!\n";
    }
}

// ================== LOGIN ==================
string role;

bool login(){
    string user, pass;
    int percobaan = 0;
    int maxCoba = 3;

    while(percobaan < maxCoba){
        cout << "\n=== LOGIN ===\n";

        cout << "User : ";
        cin >> user;

        cout << "Pass : ";
        cin >> pass;

        ifstream f("user.txt");

        // kalau file belum ada ? buat
        if(!f.is_open()){
            ofstream create("user.txt");
            create.close();
        }

        string line, u, p, r;
        bool userDitemukan = false;

        string encPass = encrypt(pass);

        while(getline(f, line)){
            stringstream ss(line);
            getline(ss, u, '|');
            getline(ss, p, '|');
            getline(ss, r, '|');

            // ? FIX BUG KAMU (kurang tanda ')')
            if(u == user){
                userDitemukan = true;

                if(p == encPass){
                    role = r;
                    cout << "Login berhasil!\n";
                    cout << "Login sebagai: " << r << endl;
                    f.close();
                    return true;
                } else {
                    cout << "Password salah!\n";
                    break;
                }
            }
        }

        f.close();

        // ? AUTO REGISTER
        if(!userDitemukan){
            cout << "User belum terdaftar.\n";
            cout << "Buat akun baru!\n";

            r = "user"; // default semua yang daftar = user

            ofstream out("user.txt", ios::app);
            out << user << "|" << encPass << "|" << r << endl;
            out.close();

            cout << "Registrasi berhasil! Silakan login ulang.\n";
        }

        percobaan++;
        cout << "Sisa percobaan: " << maxCoba - percobaan << endl;
    }

    // ? MENU SETELAH GAGAL LOGIN
    cout << "\nGagal login " << maxCoba << "x!\n";
    cout << "1. Coba lagi\n2. Ganti Password\n0. Keluar\n";
    cout << "Pilih: ";

    int pilih;
    cin >> pilih;

    if(pilih == 1){
        return login(); // ulang login
    }
    else if(pilih == 2){
        gantiPassword();
        return login(); // login lagi setelah ganti pass
    }

    return false;
}

// ================== REGISTER ==================
void registerUser(){
    string user, pass, roleInput;

    cout << "\n=== REGISTER ===\n";
    cout << "Username: "; cin >> user;
    cout << "Password: "; cin >> pass;

    // cek user sudah ada
    ifstream cek("user.txt");
    string line, u, p, r;

    while(getline(cek, line)){
        stringstream ss(line);
        getline(ss, u, '|');

        if(u == user){
            cout << "Username sudah digunakan!\n";
            cek.close();
            return;
        }
    }
    cek.close();

    // ===== PILIH ROLE =====
    cout << "Pilih role (user/admin): ";
    cin >> roleInput;

    // ===== KEAMANAN ADMIN =====
    if(roleInput == "admin"){
        string adminKey;
        cout << "Masukkan admin key: ";
        cin >> adminKey;

        if(adminKey != "1234"){   // <-- bebas kamu ubah
            cout << "Admin key salah! otomatis jadi user.\n";
            roleInput = "user";
        }
    }
    else{
        roleInput = "user";
    }

    ofstream out("user.txt", ios::app);
    out << user << "|" << encrypt(pass) << "|" << roleInput << endl;
    out.close();

    cout << "Registrasi berhasil sebagai " << roleInput << "!\n";
}

// ================== MENU ==================
void menu(){
    setColor(11);
    cout<<"\n==============================\nSISTEM MANAJEMEN TIKET\n==============================\n";

    setColor(14);
    cout<<"Login: "<<role<<endl;

    setColor(10);

    // ?? INI BAGIAN YANG DIUBAH
    if(role=="admin"){
        cout<<"\n1.Tambah 2.Tampil 3.Update 4.Hapus 5.Undo\n";
        cout<<"6.Cari 7.Sort(ID Ascending) 8.Simpan 9.Struktur 10.Referensi\n";
    }else{
        cout<<"\n2.Tampil 6.Cari\n";
    }

    cout<<"0.Keluar\n";
    setColor(7);
    cout<<"Pilih: ";
}

// ================== REFERENSI STRUKTUR DATA ==================
void referensi(){
    setColor(11);
    cout<<"\n=====================================\n";
    cout<<"   REFERENSI STRUKTUR DATA & ALGORITMA\n";
    cout<<"=====================================\n";
    setColor(7);

    cout<<"1. Linked List\n";
    cout<<"   -> Digunakan untuk menyimpan histori transaksi\n\n";

    cout<<"2. Stack\n";
    cout<<"   -> Digunakan untuk fitur undo (LIFO)\n\n";

    cout<<"3. Queue\n";
    cout<<"   -> Digunakan untuk antrian pembeli (FIFO)\n\n";

    cout<<"4. Tree (Binary Search Tree)\n";
    cout<<"   -> Digunakan untuk menyimpan ID secara hierarki\n\n";

    cout<<"5. Graph\n";
    cout<<"   -> Digunakan untuk relasi antar event\n\n";

    cout<<"6. Searching Algorithm\n";
    cout<<"   -> Linear Search & Binary Search\n\n";

    cout<<"7. Sorting Algorithm\n";
    cout<<"   -> Bubble Sort (berdasarkan ID)\n\n";

    cout<<"=====================================\n";
}

// ================== MAIN ==================
int main() {
    int pilih;

    do{
        cout << "\n=== MENU AWAL ===\n";
        cout << "1. Login\n2. Register\n0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        if(pilih == 2){
            registerUser();
        }

    }while(pilih != 1 && pilih != 0);

    if(pilih == 0) return 0;

    if(!login()) return 0;

    Sistem s;
    s.load();

    int p;
    do{
        menu();
        cin>>p;

        if(role=="admin"){
            switch(p){
                case 1: s.tambah(); break;
                case 2: s.tampil(); break;
                case 3: s.update(); break;
                case 4: s.hapus(); break;
                case 5: s.undoHapus(); break;
                case 6: s.cari(); break;
                case 7: s.bubble(); break;
                case 8: s.simpan(); break;
                case 9: s.struktur(); break;
                case 10: referensi(); break;
            }
        }else{
            if(p==2) s.tampil();
            else if(p==6) s.cari();
            else cout<<"Akses ditolak!\n";
        }

    }while(p!=0);

    return 0;
}