#include <iostream>
#include <iomanip>
using namespace std;

// ============================================================
//  STRUCT BAGASI
// ============================================================
struct Bagasi
{
    int flightTime;
    float berat;
};

// [Revisi] Tampilan cetakBagasi diperindah dengan border dan label yang lebih rapi
void cetakBagasi(Bagasi b)
{
    cout << "| Flight: " << setfill('0') << setw(4) << b.flightTime
         << " | Berat: " << fixed << setprecision(1) << setw(5) << b.berat << " kg |";
}

bool isValidTime(int t)
{
    if (t < 0 || t > 2359)
        return false;
    return (t % 100) <= 59;
}

// ============================================================
//  POHON TELUSUR BINER (PTB)
// ============================================================
struct PtbNode
{
    Bagasi data;
    PtbNode *left;
    PtbNode *right;
    PtbNode(Bagasi b) : data(b), left(nullptr), right(nullptr) {}
};

void insertPTB(PtbNode *&root, Bagasi b)
{
    if (!root)
    {
        root = new PtbNode(b);
        return;
    }
    PtbNode *c = root;
    while (true)
    {
        if (b.flightTime < c->data.flightTime)
        {
            if (!c->left)
            {
                c->left = new PtbNode(b);
                return;
            }
            c = c->left;
        }
        else
        {
            if (!c->right)
            {
                c->right = new PtbNode(b);
                return;
            }
            c = c->right;
        }
    }
}

bool searchPTB(PtbNode *root, int ft)
{
    while (root)
    {
        if (ft == root->data.flightTime)
            return true;
        root = (ft < root->data.flightTime) ? root->left : root->right;
    }
    return false;
}

void inorderPrint(PtbNode *root)
{
    if (!root)
        return;
    inorderPrint(root->left);
    cout << "   ";
    cetakBagasi(root->data);
    cout << "\n";
    inorderPrint(root->right);
}

void hapusPTB(PtbNode *&root)
{
    if (!root)
        return;
    hapusPTB(root->left);
    hapusPTB(root->right);
    delete root;
    root = nullptr;
}

// ============================================================
//  CIRCULAR QUEUE
// ============================================================
const int MAX_QUEUE = 100;

// [Revisi] Struct CircularQueue ditambahkan field 'count' agar enqueue/dequeue
//          menggunakan logika modulo (%) sehingga index memutar kembali ke awal
//          array. Sebelumnya queue menggunakan array linear biasa yang membuat
//          index 'rear' terus bertambah dan menyebabkan overflow setelah 100x
//          operasi enqueue+dequeue meskipun slot sebelumnya sudah kosong.
struct CircularQueue
{
    Bagasi items[MAX_QUEUE];
    int front, rear, count;
};

void initQueue(CircularQueue &q)
{
    q.front = 0;
    q.rear  = -1;
    q.count = 0;
}

bool isQueueEmpty(CircularQueue &q) { return q.count == 0; }
bool isQueueFull(CircularQueue &q)  { return q.count == MAX_QUEUE; }

// [Revisi] enqueue menggunakan (rear + 1) % MAX_QUEUE agar index memutar
//          secara sirkular dan tidak pernah keluar batas array
void enqueue(CircularQueue &q, Bagasi b)
{
    q.rear = (q.rear + 1) % MAX_QUEUE;
    q.items[q.rear] = b;
    q.count++;
}

// [Revisi] dequeue menggunakan (front + 1) % MAX_QUEUE agar slot yang sudah
//          di-dequeue bisa dipakai ulang oleh enqueue berikutnya
Bagasi dequeue(CircularQueue &q)
{
    Bagasi b  = q.items[q.front];
    q.front   = (q.front + 1) % MAX_QUEUE;
    q.count--;
    return b;
}

void cetakQueue(CircularQueue &q)
{
    if (isQueueEmpty(q))
    {
        cout << "   (Queue Kosong)\n";
        return;
    }
    int i = q.front;
    for (int k = 0; k < q.count; k++)
    {
        cout << "   [" << setw(2) << k + 1 << "] ";
        cetakBagasi(q.items[i]);
        cout << "\n";
        i = (i + 1) % MAX_QUEUE;
    }
}

void ptbToQueue(PtbNode *root, CircularQueue &q)
{
    if (!root)
        return;
    ptbToQueue(root->left, q);
    enqueue(q, root->data);
    ptbToQueue(root->right, q);
}

// ============================================================
//  LINKED LIST STACK
// ============================================================
struct StackNode
{
    Bagasi data;
    StackNode *next;
};
struct Stack
{
    StackNode *top;
};

void initStack(Stack &s) { s.top = nullptr; }
bool isStackEmpty(Stack &s) { return s.top == nullptr; }

void push(Stack &s, Bagasi b)
{
    StackNode *n = new StackNode();
    n->data  = b;
    n->next  = s.top;
    s.top    = n;
}

Bagasi pop(Stack &s)
{
    StackNode *h = s.top;
    Bagasi b     = h->data;
    s.top        = h->next;
    delete h;
    return b;
}

void cetakStack(Stack &s)
{
    if (isStackEmpty(s))
    {
        cout << "   (Stack Kosong)\n";
        return;
    }
    StackNode *c = s.top;
    int idx = 1;
    while (c)
    {
        cout << "   [" << setw(2) << idx++ << "] ";
        cetakBagasi(c->data);
        cout << (c == s.top ? " <-- TOP" : "");
        cout << "\n";
        c = c->next;
    }
}

void hapusStack(Stack &s)
{
    while (!isStackEmpty(s))
        pop(s);
}

// ============================================================
//  MENU HANDLERS
// ============================================================

// [Revisi] Tambahan fungsi pembantu untuk mencetak garis pembatas
//          agar tampilan menu lebih rapi dan seragam
void cetakGaris(char c = '-', int n = 50)
{
    for (int i = 0; i < n; i++) cout << c;
    cout << "\n";
}

void menu1(PtbNode *&root)
{
    // [Revisi] Seluruh input flight time dan berat dibungkus dalam loop
    //          sehingga user diberi kesempatan mengulang input ketika salah,
    //          bukan langsung keluar kembali ke main menu
    cout << "\n";
    cetakGaris('=');
    cout << "   CHECK-IN BAGASI - INPUT DATA BARU\n";
    cetakGaris('=');

    int ft;
    // [Revisi] Input flight time diulang terus sampai nilai valid dan unik
    while (true)
    {
        // [Revisi] Ditambahkan keterangan batas nilai agar user tahu
        //          rentang yang diterima (0000-2359, menit 00-59)
        cout << " Flight Time [0000-2359, cth: 0830, 1445, 2300]: ";
        cin >> ft;
        cin.ignore(1000, '\n');

        if (!isValidTime(ft))
        {
            cout << " [!] ERROR: Jam tidak valid! Rentang: 0000-2359, menit 00-59.\n";
            cout << "     Silakan input ulang.\n";
            continue; // [Revisi] Kembali ke awal loop, bukan return ke main menu
        }
        if (searchPTB(root, ft))
        {
            cout << " [!] ERROR: Flight time " << setfill('0') << setw(4) << ft
                 << " sudah ada. Harus unik.\n";
            cout << "     Silakan input ulang.\n";
            continue; // [Revisi] Kembali ke awal loop, bukan return ke main menu
        }
        break; // input valid dan unik, lanjut
    }

    float berat;
    // [Revisi] Input berat juga diulang sampai nilai positif
    while (true)
    {
        cout << " Berat Bagasi [> 0.0 kg, cth: 5.5, 12.0]: ";
        cin >> berat;
        cin.ignore(1000, '\n');

        if (berat <= 0)
        {
            cout << " [!] ERROR: Berat harus lebih dari 0.\n";
            cout << "     Silakan input ulang.\n";
            continue; // [Revisi] Kembali ke awal loop, bukan return ke main menu
        }
        break;
    }

    Bagasi b = {ft, berat};
    insertPTB(root, b);
    cetakGaris();
    cout << " [OK] Data berhasil ditambahkan ke Database PTB:\n";
    cout << "      ";
    cetakBagasi(b);
    cout << "\n";
    cetakGaris();
    system("pause");
}

void menu2(PtbNode *root)
{
    cout << "\n";
    cetakGaris('=');
    cout << "   DATABASE BAGASI (PTB - Urutan Inorder)\n";
    cetakGaris('=');
    if (!root)
        cout << "   (Database Kosong)\n";
    else
        inorderPrint(root);
    cetakGaris();
    system("pause");
}

void menu3(PtbNode *&root, CircularQueue &q)
{
    cout << "\n";
    cetakGaris('=');
    cout << "   PINDAHKAN DATA PTB -> KONVEYOR (QUEUE)\n";
    cetakGaris('=');
    if (!root)
    {
        cout << " [!] GAGAL: PTB Kosong! Input data dulu di Menu 1.\n";
        cetakGaris();
        system("pause");
        return;
    }
    ptbToQueue(root, q);
    hapusPTB(root);
    cout << " [OK] Semua data berhasil dipindahkan ke Queue Konveyor.\n";
    cout << " [i]  Database PTB sekarang telah dikosongkan.\n";
    cetakGaris();
    system("pause");
}

void menu4(CircularQueue &q)
{
    cout << "\n";
    cetakGaris('=');
    cout << "   ANTRIAN KONVEYOR (CIRCULAR QUEUE)\n";
    cetakGaris('=');
    cetakQueue(q);
    cetakGaris();
    system("pause");
}

void menu5(CircularQueue &q, Stack &s)
{
    cout << "\n";
    cetakGaris('=');
    cout << "   PROSES SCANNING X-RAY\n";
    cetakGaris('=');
    if (isQueueEmpty(q))
    {
        cout << " [!] GAGAL: Konveyor kosong! Load data dulu di Menu 3.\n";
        cetakGaris();
        system("pause");
        return;
    }
    cout << " Aturan: Berat > 9.3 kg => OVERWEIGHT (masuk Stack isolasi)\n";
    cetakGaris();
    int no = 1;
    while (!isQueueEmpty(q))
    {
        Bagasi b = dequeue(q);
        cout << " [" << setw(2) << no++ << "] Scan ";
        cetakBagasi(b);
        if (b.berat > 9.3f)
        {
            push(s, b);
            cout << "\n       STATUS: >> OVERWEIGHT! << (Masuk Stack)\n";
        }
        else
        {
            cout << "\n       STATUS:    AMAN          (Lolos ke Pesawat)\n";
        }
    }
    cetakGaris();
    cout << " [OK] Konveyor kosong. Proses scanning selesai.\n";
    cetakGaris();
    system("pause");
}

void menu6(Stack &s)
{
    cout << "\n";
    cetakGaris('=');
    cout << "   AREA ISOLASI - TUMPUKAN OVERWEIGHT (STACK)\n";
    cetakGaris('=');
    cetakStack(s);
    cetakGaris();
    system("pause");
}

void menu7(Stack &s)
{
    cout << "\n";
    cetakGaris('=');
    cout << "   PEMERIKSAAN MANUAL (POP SEMUA DARI STACK)\n";
    cetakGaris('=');
    if (isStackEmpty(s))
    {
        cout << " [i] Stack kosong. Tidak ada bagasi overweight.\n";
        cetakGaris();
        system("pause");
        return;
    }
    int no = 1;
    while (!isStackEmpty(s))
    {
        Bagasi b = pop(s);
        cout << " [" << setw(2) << no++ << "] Petugas memeriksa ";
        cetakBagasi(b);
        cout << " => SELESAI\n";
    }
    cetakGaris();
    cout << " [OK] Semua bagasi overweight telah diperiksa. Stack kosong.\n";
    cetakGaris();
    system("pause");
}

// ============================================================
//  MAIN
// ============================================================
int main()
{
    PtbNode      *root = nullptr;
    CircularQueue q;
    Stack         s;
    initQueue(q);
    initStack(s);

    int pilihan;
    do
    {
        // [Revisi] Tampilan menu utama diperindah dengan border dan ikon
        cout << "\n";
        cout << "##################################################\n";
        cout << "#       SISTEM KEAMANAN BANDARA - X-RAY          #\n";
        cout << "##################################################\n";
        cout << "#  1. [PTB]          Check-In Bagasi             #\n";
        cout << "#  2. [PTB]          Lihat Database Bagasi        #\n";
        cout << "#  3. [PTB->Queue]   Pindahkan ke Konveyor       #\n";
        cout << "#  4. [Queue]        Lihat Antrian Konveyor       #\n";
        cout << "#  5. [Queue->Stack] Proses Scanning X-Ray       #\n";
        cout << "#  6. [Stack]        Lihat Tumpukan Overweight    #\n";
        cout << "#  7. [Stack]        Pemeriksaan Manual           #\n";
        cout << "#  0.                Keluar                       #\n";
        cout << "##################################################\n";
        cout << "  Pilihan Anda: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');

        switch (pilihan)
        {
        case 1: menu1(root);    break;
        case 2: menu2(root);    break;
        case 3: menu3(root, q); break;
        case 4: menu4(q);       break;
        case 5: menu5(q, s);    break;
        case 6: menu6(s);       break;
        case 7: menu7(s);       break;
        case 0:
            hapusPTB(root);
            hapusStack(s);
            cout << "\n  Terima kasih! Program selesai.\n\n";
            break;
        default:
            cout << " [!] Pilihan tidak valid. Coba lagi.\n";
        }
    } while (pilihan != 0);

    return 0;
}
