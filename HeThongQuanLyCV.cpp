#include <iostream>
#include <vector>
#include <string>
using namespace std;


enum TrangThai {
    DANG_LAM = 1,
    HOAN_THANH,
    KHONG_HOAN_THANH
};


class CongViec {
public:
    int maCV;
    string noiDung;
    int thoiGian; 
    string ngayTao;
    TrangThai trangThai;

    
    CongViec(int ma, string nd, int tg, string ngay) {
        maCV = ma;
        noiDung = nd;
        thoiGian = tg;
        ngayTao = ngay;
        trangThai = DANG_LAM; 
    }


    void hienThi() {
        cout << "Ma CV: " << maCV
             << " | Noi dung: " << noiDung
             << " | Thoi gian: " << thoiGian << " gio"
             << " | Ngay tao: " << ngayTao
             << " | Trang thai: ";

        if (trangThai == DANG_LAM) cout << "Dang lam";
        else if (trangThai == HOAN_THANH) cout << "Hoan thanh";
        else cout << "Khong hoan thanh";

        cout << endl;
    }
};


class QuanLyCongViec {
private:
    vector<CongViec> ds;
    int autoID = 1;

public:
    
    void themCongViec() {
        string noiDung, ngay;
        int thoiGian;

        cin.ignore();
        cout << "Nhap noi dung: ";
        getline(cin, noiDung);

        cout << "Nhap thoi gian (gio): ";
        cin >> thoiGian;

        cin.ignore();
        cout << "Nhap ngay tao (dd/MM/yyyy): ";
        getline(cin, ngay);

        CongViec cv(autoID++, noiDung, thoiGian, ngay);
        ds.push_back(cv);

        cout << "Them cong viec thanh cong!\n";
    }

 
    void hienThiDanhSach() {
        if (ds.empty()) {
            cout << "Danh sach trong!\n";
            return;
        }
        for (int i = 0; i < ds.size(); i++) {
            ds[i].hienThi();
        }
    }

   
    void capNhatNoiDung() {
        int ma;
        cin >> ma;
        cin.ignore();

        for (int i = 0; i < ds.size(); i++) {
            if (ds[i].maCV == ma) {
                cout << "Nhap noi dung moi: ";
                getline(cin, ds[i].noiDung);
                cout << "Cap nhat thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay cong viec!\n";
    }

    
    void chuyenTrangThai() {
        int ma, chon;
        cin >> ma;

        for (int i = 0; i < ds.size(); i++) {
            if (ds[i].maCV == ma) {
                if (ds[i].trangThai != DANG_LAM) {
                    cout << "Chi duoc doi trang thai khi dang lam!\n";
                    return;
                }
                cout << "1. Hoan thanh\n2. Khong hoan thanh\n";
                cin >> chon;

                if (chon == 1)
                    ds[i].trangThai = HOAN_THANH;
                else
                    ds[i].trangThai = KHONG_HOAN_THANH;

                cout << "Doi trang thai thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay cong viec!\n";
    }

    
    void locTheoTrangThai() {
        int chon;
        cin >> chon;
        TrangThai tt = (TrangThai)chon;

        bool found = false;
        for (int i = 0; i < ds.size(); i++) {
            if (ds[i].trangThai == tt) {
                ds[i].hienThi();
                found = true;
            }
        }
        if (!found) cout << "Khong co cong viec phu hop!\n";
    }
};


int main() {
    QuanLyCongViec ql;
    int choice;

    do {
        cout << "\n-------- MENU --------\n";
        cout << "1. Hien thi danh sach\n";
        cout << "2. Them cong viec\n";
        cout << "3. Cap nhat noi dung\n";
        cout << "4. Chuyen trang thai\n";
        cout << "5. Loc theo trang thai\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";
        cin >> choice;

        switch (choice) {
            case 1:
                ql.hienThiDanhSach();
                break;
            case 2:
                ql.themCongViec();
                break;
            case 3:
                cout << "Nhap ma CV: ";
                ql.capNhatNoiDung();
                break;
            case 4:
                cout << "Nhap ma CV: ";
                ql.chuyenTrangThai();
                break;
            case 5:
                cout << "1.Dang lam  2.Hoan thanh  3.Khong hoan thanh\n";
                ql.locTheoTrangThai();
                break;
            case 0:
                cout << "Thoat chuong trinh!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 0);

    return 0;
}

