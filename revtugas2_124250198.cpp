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

void cetakBagasi(Bagasi b)
{
    cout << "[Flight:" << setfill('0') << setw(4) << b.flightTime
         << "|Berat:" << fixed << setprecision(1) << b.berat << "kg]";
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
    cout << "   -> ";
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

struct CircularQueue
{
    Bagasi items[MAX_QUEUE];
    int front, rear, count;
};

void initQueue(CircularQueue &q)
{
    q.front = 0;
    q.rear = -1;
    q.count = 0;
}
bool isQueueEmpty(CircularQueue &q) { return q.count == 0; }
bool isQueueFull(CircularQueue &q) { return q.count == MAX_QUEUE; }

void enqueue(CircularQueue &q, Bagasi b)
{
    q.rear = (q.rear + 1) % MAX_QUEUE;
    q.items[q.rear] = b;
    q.count++;
}

Bagasi dequeue(CircularQueue &q)
{
    Bagasi b = q.items[q.front];
    q.front = (q.front + 1) % MAX_QUEUE;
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
        cout << "   -> ";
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
    n->data = b;
    n->next = s.top;
    s.top = n;
}

Bagasi pop(Stack &s)
{
    StackNode *h = s.top;
    Bagasi b = h->data;
    s.top = h->next;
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
    while (c)
    {
        cout << "   [TOP] ";
        cetakBagasi(c->data);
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
void menu1(PtbNode *&root)
{
    cout << "\n--- Input Data Bagasi Baru ---\n";
    int ft;
    cout << "Flight Time (Format HHMM, cth: 1430): ";
    cin >> ft;
    cin.ignore(1000, '\n');

    if (!isValidTime(ft))
    {
        cout << "ERROR: Format jam tidak valid (0000 - 2359, menit 00-59).\n";
        system("pause");
        return;
    }
    if (searchPTB(root, ft))
    {
        cout << "ERROR: Flight time " << setfill('0') << setw(4) << ft
             << " sudah ada. Harus unik.\n";
        system("pause");
        return;
    }

    float berat;
    cout << "Berat Bagasi (kg, harus > 0): ";
    cin >> berat;
    cin.ignore(1000, '\n');

    if (berat <= 0)
    {
        cout << "ERROR: Berat harus positif.\n";
        system("pause");
        return;
    }

    Bagasi b = {ft, berat};
    insertPTB(root, b);
    cout << "\n-> Data berhasil masuk ke Database PTB.\n";
    system("pause");
}

void menu2(PtbNode *root)
{
    cout << "\n--- Isi Database Bagasi (PTB Inorder) ---\n";
    if (!root)
        cout << "   (Database Kosong)\n";
    else
        inorderPrint(root);
    system("pause");
}

void menu3(PtbNode *&root, CircularQueue &q)
{
    cout << "\n--- Memindahkan Data ke Konveyor ---\n";
    if (!root)
    {
        cout << "GAGAL: PTB Kosong! Input data dulu di Menu 1.\n";
        system("pause");
        return;
    }
    ptbToQueue(root, q);
    hapusPTB(root);
    cout << "-> SUKSES: Semua data dipindahkan dari PTB ke Queue Konveyor.\n";
    cout << "-> INFO: Database PTB sekarang telah dikosongkan.\n";
    system("pause");
}

void menu4(CircularQueue &q)
{
    cout << "\n--- Isi Antrian Konveyor (Queue) ---\n";
    cetakQueue(q);
    system("pause");
}

void menu5(CircularQueue &q, Stack &s)
{
    cout << "\n--- Memulai Proses Scanning X-Ray ---\n";
    if (isQueueEmpty(q))
    {
        cout << "GAGAL: Konveyor kosong! Load data dulu di Menu 3.\n";
        system("pause");
        return;
    }
    cout << "Aturan Filter: Berat > 9.3 kg = OVERWEIGHT (masuk Stack)\n\n";
    while (!isQueueEmpty(q))
    {
        Bagasi b = dequeue(q);
        cout << "Scan: ";
        cetakBagasi(b);
        if (b.berat > 9.3f)
        {
            push(s, b);
            cout << " -> STATUS: OVERWEIGHT! (Push ke Stack)\n";
        }
        else
        {
            cout << " -> STATUS: AMAN (Lolos ke Pesawat)\n";
        }
    }
    cout << "\n-> Konveyor telah kosong. Proses scanning selesai.\n";
    system("pause");
}

void menu6(Stack &s)
{
    cout << "\n--- Isi Area Isolasi (Tumpukan Stack) ---\n";
    cetakStack(s);
    system("pause");
}

void menu7(Stack &s)
{
    cout << "\n--- Pemeriksaan Manual (Pop Stack sampai habis) ---\n";
    if (isStackEmpty(s))
    {
        cout << "INFO: Stack kosong. Tidak ada bagasi overweight.\n";
        system("pause");
        return;
    }
    while (!isStackEmpty(s))
    {
        Bagasi b = pop(s);
        cout << "Petugas memeriksa: ";
        cetakBagasi(b);
        cout << " -> SELESAI DIPERIKSA.\n";
    }
    cout << "\n-> Semua bagasi overweight telah diperiksa. Tumpukan kosong.\n";
    system("pause");
}

// ============================================================
//  MAIN
// ============================================================
int main()
{
    PtbNode *root = nullptr;
    CircularQueue q;
    Stack s;
    initQueue(q);
    initStack(s);

    int pilihan;
    do
    {
        cout << "\n=== Sistem Keamanan Bandara ===\n";
        cout << "1. [PTB] Check-In Bagasi (Input Data)\n";
        cout << "2. [PTB] Lihat Database Bagasi (Cetak PTB)\n";
        cout << "3. [PTB -> Queue] Pindahkan Semua ke Konveyor (Hapus PTB)\n";
        cout << "4. [Queue] Lihat Antrian Konveyor (Cetak Queue)\n";
        cout << "5. [Queue -> Stack] Proses Scanning X-Ray\n";
        cout << "6. [Stack] Lihat Tumpukan Overweight (Cetak Stack)\n";
        cout << "7. [Stack Process] Pemeriksaan Manual (Pop Semua)\n";
        cout << "0. Keluar\n";
        cout << "Pilihan Anda: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');

        switch (pilihan)
        {
        case 1:
            menu1(root);
            break;
        case 2:
            menu2(root);
            break;
        case 3:
            menu3(root, q);
            break;
        case 4:
            menu4(q);
            break;
        case 5:
            menu5(q, s);
            break;
        case 6:
            menu6(s);
            break;
        case 7:
            menu7(s);
            break;
        case 0:
            hapusPTB(root);
            hapusStack(s);
            cout << "\nKeluar dari program...\nTerima kasih!\n";
            break;
        default:
            cout << "Pilihan tidak valid. Coba lagi.\n";
        }
    } while (pilihan != 0);

    return 0;
}
