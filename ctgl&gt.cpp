#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>   // Thu vien cho system("cls")
#include <algorithm> // Thu vien cho swap()

using namespace std;

// C?u trúc Sinh viên
struct SinhVien {
    int maSV;
    string hoDem, ten;
    float diemTB;
    string tenLop;
    SinhVien* next;
};

// Tao nut moi
SinhVien* taoNut(int ma, string hodem, string t, float dtb, string lop) {
    SinhVien* p = new SinhVien;
    p->maSV = ma;
    p->hoDem = hodem;
    p->ten = t;
    p->diemTB = dtb;
    p->tenLop = lop;
    p->next = NULL; // Sua nullptr thanh NULL de tuong thich Dev-C++ cu
    return p;
}

// === Giao dien ===
void inKhungTieuDe() {
    system("cls");
    cout << string(60, '=') << endl;
    cout << "          CHUONG TRINH QUAN LY SINH VIEN          " << endl;
    cout << string(60, '=') << endl;
}

void inMenu() {
    cout << "1. Tao danh sach sinh vien.\n";
    cout << "2. Hien thi danh sach sinh vien.\n";
    cout << "3. Them mot sinh vien vao danh sach.\n";
    cout << "4. Liet ke danh sach sinh vien theo diem trung binh giam dan.\n";
    cout << "5. Liet ke cac sinh vien hoc luc gioi.\n";
    cout << "6. Liet ke cac sinh vien thuoc mot lop nao do.\n";
    cout << "7. Liet ke cac sinh vien co diem trung binh trong khoang [a, b].\n";
    cout << "0. Thoat chuong trinh.\n";
    cout << string(60, '-') << endl;
}

// In tieu de
void inTieuDeBang() {
    cout << left
         << setw(8)  << "Ma SV"
         << setw(20) << "Ho dem"
         << setw(10) << "Ten"
         << setw(10) << "Diem TB"
         << setw(15) << "Lop" << endl;
    cout << string(65, '-') << endl;
}

// === MD 1 Tao danh sach ===
void taoDanhSach(SinhVien*& head) {
    int ma;
    string hodem, ten, lop;
    float dtb;

    inKhungTieuDe();
    cout << "1. Tao danh sach sinh vien.\n";
    cout << string(60, '-') << endl;

    while (true) {
        cout << "Nhap ma so sinh vien (0 de dung): ";
        cin >> ma;
        if (ma <= 0) break;
        cin.ignore();
        
        cout << "Nhap Ho dem (Vi du: Nguyen Van): ";
        getline(cin, hodem);
        
        cout << "Nhap Ten (Vi du: An): "; // DA SUA: Cho phep nhap ten
        getline(cin, ten);
        
        cout << "Nhap diem trung binh: ";
        cin >> dtb;
        cin.ignore();
        
        cout << "Nhap ten lop: ";
        getline(cin, lop);

        SinhVien* nutMoi = taoNut(ma, hodem, ten, dtb, lop);
        nutMoi->next = head;
        head = nutMoi;
        cout << "--> Da them SV.\n\n";
    }
    cout << "\nTao danh sach thanh cong!\n";
    system("pause");
}

// === MD 2 : Hien thi danh sach ===
void hienThiDanhSach(SinhVien* head) {
    inKhungTieuDe();
    cout << "2. Hien thi danh sach sinh vien.\n";
    cout << string(60, '-') << endl;

    if (!head) {
        cout << "Danh sach rong!\n";
    } else {
        inTieuDeBang();
        SinhVien* p = head;
        while (p) {
            cout << left
                 << setw(8)  << p->maSV
                 << setw(20) << p->hoDem
                 << setw(10) << p->ten
                 << setw(10) << fixed << setprecision(2) << p->diemTB
                 << setw(15) << p->tenLop << endl;
            p = p->next;
        }
    }
    system("pause");
}

// === MD 3: Them vao vi tri ===
void themSinhVien(SinhVien*& head) {
    int ma, viTri;
    string hodem, ten, lop;
    float dtb;

    inKhungTieuDe();
    cout << "3. Them mot sinh vien vao danh sach.\n";
    cout << string(60, '-') << endl;

    cout << "Nhap ma so sinh vien: ";
    cin >> ma;
    if (ma <= 0) return;
    cin.ignore();
    
    cout << "Nhap Ho dem: ";
    getline(cin, hodem);
    
    cout << "Nhap Ten: "; // DA SUA: Them nhap ten
    getline(cin, ten);
    
    cout << "Nhap diem trung binh: ";
    cin >> dtb;
    cin.ignore();
    
    cout << "Nhap ten lop: ";
    getline(cin, lop);
    
    cout << "Nhap vi tri chen (1,2,...): ";
    cin >> viTri;

    SinhVien* nutMoi = taoNut(ma, hodem, ten, dtb, lop);

    if (viTri <= 1) { // Xu ly truong hop nhap <= 1
        nutMoi->next = head;
        head = nutMoi;
    } else {
        SinhVien* p = head;
        for (int i = 1; i < viTri - 1 && p; i++) p = p->next;
        if (!p) {
            // Neu vi tri lon hon do dai danh sach, chen vao cuoi
            SinhVien* tail = head;
            while(tail && tail->next) tail = tail->next;
            if(tail) tail->next = nutMoi;
            else head = nutMoi;
        } else {
            nutMoi->next = p->next;
            p->next = nutMoi;
        }
    }
    cout << "\nThem sinh vien thanh cong!\n";
    system("pause");
}

// === MODULE 4: Sap xep giam dan diem TB ===
void sapXepGiamDan(SinhVien*& head) {
    if (!head) return;
    bool swapped;
    do {
        swapped = false;
        SinhVien* p = head;
        while (p->next) {
            if (p->diemTB < p->next->diemTB) {
                // Su dung swap tu thu vien algorithm
                swap(p->maSV, p->next->maSV);
                swap(p->hoDem, p->next->hoDem);
                swap(p->ten, p->next->ten);
                swap(p->diemTB, p->next->diemTB);
                swap(p->tenLop, p->next->tenLop);
                swapped = true;
            }
            p = p->next;
        }
    } while (swapped);
}

void lietKeGiamDan(SinhVien* head) {
    // ... Copy logic from hienThiDanhSach but sorted ...
    // De tranh phuc tap hoa bo nho, ta chi can sap xep tren ban sao
    
    inKhungTieuDe();
    cout << "4. Liet ke danh sach sinh vien theo diem trung binh giam dan.\n";
    cout << string(60, '-') << endl;

    if (!head) {
        cout << "Danh sach rong!\n";
        system("pause");
        return;
    }

    // Sao chep danh sach
    SinhVien* tempHead = NULL;
    SinhVien* p = head;
    while (p) {
        SinhVien* nut = taoNut(p->maSV, p->hoDem, p->ten, p->diemTB, p->tenLop);
        nut->next = tempHead; // Chen vao dau cho nhanh
        tempHead = nut;
        p = p->next;
    }
    
    sapXepGiamDan(tempHead);
    
    // Hien thi
    inTieuDeBang();
    p = tempHead;
    while (p) {
        cout << left
             << setw(8)  << p->maSV
             << setw(20) << p->hoDem
             << setw(10) << p->ten
             << setw(10) << fixed << setprecision(2) << p->diemTB
             << setw(15) << p->tenLop << endl;
        p = p->next;
    }

    // Giai phong danh sach tam
    while (tempHead) {
        SinhVien* x = tempHead;
        tempHead = tempHead->next;
        delete x;
    }
    system("pause");
}

// === MODULE 5: Liet ke sinh vien gioi (=>8)
void lietKeGioi(SinhVien* head) {
    inKhungTieuDe();
    cout << "5. Liet ke cac sinh vien hoc luc gioi.\n";
    cout << string(60, '-') << endl;

    inTieuDeBang();
    SinhVien* p = head;
    bool co = false;
    while (p) {
        if (p->diemTB >= 8.0) {
            cout << left
                 << setw(8)  << p->maSV
                 << setw(20) << p->hoDem
                 << setw(10) << p->ten
                 << setw(10) << fixed << setprecision(2) << p->diemTB
                 << setw(15) << p->tenLop << endl;
            co = true;
        }
        p = p->next;
    }
    if (!co) cout << "\nKhong co sinh vien hoc luc gioi!\n";
    system("pause");
}

// === MODULE 6: LI?T KÊ THEO L?P ===
void lietKeTheoLop(SinhVien* head) {
    string lop;
    inKhungTieuDe();
    cout << "6. Liet ke cac sinh vien thuoc mot lop nao do.\n";
    cout << string(60, '-') << endl;
    cout << "Nhap ten lop can tim: ";
    cin.ignore();
    getline(cin, lop);

    inTieuDeBang();
    SinhVien* p = head;
    bool co = false;
    while (p) {
        if (p->tenLop == lop) {
            cout << left
                 << setw(8)  << p->maSV
                 << setw(20) << p->hoDem
                 << setw(10) << p->ten
                 << setw(10) << fixed << setprecision(2) << p->diemTB
                 << setw(15) << p->tenLop << endl;
            co = true;
        }
        p = p->next;
    }
    if (!co) cout << "\nKhong co sinh vien trong lop nay!\n";
    system("pause");
}

// === MODULE 7: LI?T KÊ THEO KHO?NG ÐI?M [a, b] ===
void lietKeKhoangDiem(SinhVien* head) {
    float a, b;
    inKhungTieuDe();
    cout << "7. Liet ke cac sinh vien co diem trung binh trong khoang [a, b].\n";
    cout << string(60, '-') << endl;
    cout << "Nhap a: "; cin >> a;
    cout << "Nhap b: "; cin >> b;
    if (a > b) swap(a, b);

    inTieuDeBang();
    SinhVien* p = head;
    bool co = false;
    while (p) {
        if (p->diemTB >= a && p->diemTB <= b) {
            cout << left
                 << setw(8)  << p->maSV
                 << setw(20) << p->hoDem
                 << setw(10) << p->ten
                 << setw(10) << fixed << setprecision(2) << p->diemTB
                 << setw(15) << p->tenLop << endl;
            co = true;
        }
        p = p->next;
    }
    if (!co) cout << "\nKhong co sinh vien nao!\n";
    system("pause");
}

// Gi?i phóng b? nh?
void giaiPhong(SinhVien*& head) {
    while (head) {
        SinhVien* temp = head;
        head = head->next;
        delete temp;
    }
}

// === MAIN ===
int main() {
    SinhVien* head = NULL; // Dung NULL thay vi nullptr
    int chon;

    do {
        inKhungTieuDe();
        inMenu();
        cout << "Lua chon cua ban: ";
        cin >> chon;

        switch (chon) {
            case 1: taoDanhSach(head); break;
            case 2: hienThiDanhSach(head); break;
            case 3: themSinhVien(head); break;
            case 4: lietKeGiamDan(head); break;
            case 5: lietKeGioi(head); break;
            case 6: lietKeTheoLop(head); break;
            case 7: lietKeKhoangDiem(head); break;
            case 0:
                cout << "Thoat chuong trinh...\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
                system("pause");
        }
    } while (chon != 0);

    giaiPhong(head);
    return 0;
}
