// DE 24 - HE THONG QUAN LY KHOAN VAY NGAN HANG
// Kien thuc: lop, mang dong, toan tu, ke thua ao, da hinh, template.
// Tien: VND; lai suat: %/nam; ngay vay: dd/mm/yyyy.
#include <iostream>
#include <iomanip>
#include <string.h>
using namespace std;

// ==================== HAM HO TRO (BO SUNG) ====================

char* SaoChepChuoi(const char* s) 
{
    if (s == NULL) s = "";
    char* p = new char[strlen(s) + 1];
    strcpy(p, s);
    return p;
}

void GanChuoi(char*& dich, const char* nguon)
{
    char* moi = SaoChepChuoi(nguon);
    delete[] dich;
    dich = moi;
}

bool conDuLieuNhap = true;

bool ChiCoKhoangTrang(const char* s)
{
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] != ' ' && s[i] != '\t' && s[i] != '\r') return false;
    return true;
}

void NhapChuoi(const char* thongBao, char s[], int kichThuoc)
{
    s[0] = '\0';
    if (!conDuLieuNhap) return;
    do
    {
        cout << thongBao;
        if (!cin.getline(s, kichThuoc))
        {
            conDuLieuNhap = false;
            s[0] = '\0';
            return;
        }
        if (ChiCoKhoangTrang(s)) cout << "Khong duoc de trong. Nhap lai!\n";
    } while (ChiCoKhoangTrang(s));
}

void NhapVaGanChuoi(char*& dich, const char* thongBao)
{
    char s[256];
    NhapChuoi(thongBao, s, 256);
    if (conDuLieuNhap) GanChuoi(dich, s);
}

bool DocSo(const char s[], double& x)
{
    int i = 0;
    while (s[i] == ' ' || s[i] == '\t') i++;
    int dau = 1;
    if (s[i] == '-') { dau = -1; i++; }
    else if (s[i] == '+') i++;
    bool coChuSo = false;
    x = 0;
    while (s[i] >= '0' && s[i] <= '9')
    {
        coChuSo = true;
        x = x * 10 + s[i] - '0';
        if (x > 1e15) return false;
        i++;
    }
    if (s[i] == '.')
    {
        i++;
        double heSo = 0.1;
        while (s[i] >= '0' && s[i] <= '9')
        {
            coChuSo = true;
            x += (s[i] - '0') * heSo;
            heSo *= 0.1;
            i++;
        }
    }
    while (s[i] == ' ' || s[i] == '\t' || s[i] == '\r') i++;
    x *= dau;
    return coChuSo && s[i] == '\0' && x <= 1e15;
}

double NhapSoThuc(const char* thongBao, double nhoNhat = 0)
{
    char s[256];
    double x;
    while (true)
    {
        NhapChuoi(thongBao, s, 256);
        if (!conDuLieuNhap) return nhoNhat;
        if (DocSo(s, x) && x >= nhoNhat) return x;
        cout << "Nhap so hop le tu " << nhoNhat << " den 1000000000000000.\n";
    }
}

int NhapSoNguyen(const char* thongBao, int nhoNhat, int lonNhat)
{
    while (true)
    {
        double x = NhapSoThuc(thongBao, nhoNhat);
        if (!conDuLieuNhap) return nhoNhat;
        if (x <= lonNhat)
        {
            int n = x;
            if (n == x) return n;
        }
        cout << "Nhap so nguyen tu " << nhoNhat << " den " << lonNhat << ".\n";
    }
}

bool NgayHopLe(const char s[])
{
    if (strlen(s) != 10 || s[2] != '/' || s[5] != '/') return false;
    for (int i = 0; i < 10; i++)
        if (i != 2 && i != 5 && (s[i] < '0' || s[i] > '9')) return false;
    int d = (s[0] - '0') * 10 + s[1] - '0';
    int m = (s[3] - '0') * 10 + s[4] - '0';
    int y = (s[6] - '0') * 1000 + (s[7] - '0') * 100 +
            (s[8] - '0') * 10 + s[9] - '0';
    if (y < 1 || m < 1 || m > 12) return false;
    int soNgay[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)) soNgay[1] = 29;
    return d >= 1 && d <= soNgay[m - 1];
}

void NhapNgay(char s[])
{
    do
    {
        NhapChuoi("Ngay vay (dd/mm/yyyy): ", s, 256);
        if (!conDuLieuNhap) return;
        if (!NgayHopLe(s)) cout << "Ngay khong hop le. Nhap lai!\n";
    } while (!NgayHopLe(s));
}

const char* TenLoai(int loai)
{
    if (loai == 1) return "Vay tin chap";
    if (loai == 2) return "Vay the chap";
    if (loai == 3) return "Vay hon hop";
    return "Khong xac dinh";
}

int ChonLoai()
{
    cout << "1. Vay tin chap\n2. Vay the chap\n3. Vay hon hop\n";
    return NhapSoNguyen("Chon loai: ", 1, 3);
}

// ==================== MUC 1. LOP CO SO KHOAN VAY ====================
class KhoanVay
{
protected:
    char *maKV, *tenKH, *chiNhanh, *ngayVay;
    double soTienVay;
    int soThang;

public:
    KhoanVay()
    {
        maKV = SaoChepChuoi("");
        tenKH = SaoChepChuoi("");
        chiNhanh = SaoChepChuoi(""); 
        ngayVay = SaoChepChuoi("");
        soTienVay = 0; 
        soThang = 1;
    }

    KhoanVay(const char* ma, const char* ten, const char* cn,
             const char* ngay, double tien, int thang)
    {
        maKV = SaoChepChuoi(ma); 
        tenKH = SaoChepChuoi(ten);
        chiNhanh = SaoChepChuoi(cn); 
        ngayVay = SaoChepChuoi(ngay);
        soTienVay = tien >= 0 ? tien : 0;
        soThang = thang > 0 ? thang : 1;
    }

    KhoanVay(const KhoanVay& x)
    {
        maKV = SaoChepChuoi(x.maKV); 
        tenKH = SaoChepChuoi(x.tenKH);
        chiNhanh = SaoChepChuoi(x.chiNhanh); 
        ngayVay = SaoChepChuoi(x.ngayVay);
        soTienVay = x.soTienVay; 
        soThang = x.soThang;
    }

    KhoanVay& operator=(const KhoanVay& x)
    {
        if (this != &x)
        {
            GanChuoi(maKV, x.maKV); 
            GanChuoi(tenKH, x.tenKH);
            GanChuoi(chiNhanh, x.chiNhanh); 
            GanChuoi(ngayVay, x.ngayVay);
            soTienVay = x.soTienVay; soThang = x.soThang;
        }
        return *this;
    }

    virtual ~KhoanVay()
    {
        delete[] maKV; delete[] tenKH; delete[] chiNhanh; delete[] ngayVay;
    }

    virtual double TienTraHangThang() const = 0;
    virtual int Loai() const = 0;
    // Goi ham tao sao chep dung lop khi sao chep danh sach da hinh.
    virtual KhoanVay* SaoChep() const = 0;

    virtual void Nhap()
    {
        NhapVaGanChuoi(maKV, "Ma khoan vay: ");
        NhapVaGanChuoi(tenKH, "Ten khach hang: ");
        NhapVaGanChuoi(chiNhanh, "Chi nhanh: ");
        char ngay[256];
        NhapNgay(ngay);
        if (conDuLieuNhap) GanChuoi(ngayVay, ngay);
        soTienVay = NhapSoThuc("So tien vay (VND): ");
        soThang = NhapSoNguyen("So thang vay: ", 1, 2147483647);
    }

    virtual void Xuat() const
    {
        cout << fixed << setprecision(2);
        cout << "Ma khoan vay: " << maKV << " | Loai: " << TenLoai(Loai()) << '\n';
        cout << "Khach hang: " << tenKH << " | Chi nhanh: " << chiNhanh << '\n';
        cout << "Ngay vay: " << ngayVay << " | So thang: " << soThang << '\n';
        cout << "So tien vay: " << soTienVay << " VND\n";
    }

    const char* GetMa() const { return maKV; }
    const char* GetTen() const { return tenKH; }
    const char* GetChiNhanh() const { return chiNhanh; }
    const char* GetNgay() const { return ngayVay; }
    double GetSoTienVay() const { return soTienVay; }
    int GetSoThang() const { return soThang; }
};

// ==================== MUC 2. LOP VAY TIN CHAP ====================
class VayTinChap : virtual public KhoanVay
{
protected:
    double laiSuat;
    int diemTD;
    char* mucDich;

    void NhapTinChap()
    {
        laiSuat = NhapSoThuc("Lai suat (%/nam): ");
        diemTD = NhapSoNguyen("Diem tin dung: ", 0, 2147483647);
        NhapVaGanChuoi(mucDich, "Muc dich vay: ");
    }

    void XuatTinChap() const
    {
        cout << "Lai suat: " << laiSuat << "%/nam | Diem tin dung: " << diemTD << '\n';
        cout << "Muc dich: " << mucDich << '\n';
    }

public:
    VayTinChap() : KhoanVay()
    {
        laiSuat = 0; diemTD = 0; mucDich = SaoChepChuoi("");
    }
    // Ham tao co tham so cho KhoanVayTinChap
    VayTinChap(const char* ma, const char* ten, const char* cn, const char* ngay,
               double tien, int thang, double lai, int diem, const char* md)
        : KhoanVay(ma, ten, cn, ngay, tien, thang)
    {
        laiSuat = lai >= 0 ? lai : 0;
        diemTD = diem >= 0 ? diem : 0;
        mucDich = SaoChepChuoi(md);
    }

    //Ham tao sao chep cho KhoanVayTinChap
    VayTinChap(const VayTinChap& x) : KhoanVay(x)
    {
        laiSuat = x.laiSuat; diemTD = x.diemTD;
        mucDich = SaoChepChuoi(x.mucDich);
    }

    VayTinChap& operator=(const VayTinChap& x)
    {
        if (this != &x)
        {
            KhoanVay::operator=(x);
            laiSuat = x.laiSuat; diemTD = x.diemTD;
            GanChuoi(mucDich, x.mucDich);
        }
        return *this;
    }

    // Hàm hủy giải phóng bộ nhớ cho KhoanVayTinChap
    virtual ~VayTinChap() { delete[] mucDich; }

    // Hàm tính tiền lãi hàng tháng cho KhoanVayTinChap
    double TienLai() const
    {
        double lai = soTienVay * laiSuat / 100 / 12;
        if (diemTD >= 700) lai *= 0.9;
        return lai;
    }
    // Hàm tính tiền trả hàng tháng cho KhoanVayTinChap
    double TienTraHangThang() const override
    {
        return soTienVay / soThang + TienLai();
    }

    // Hàm trả về loại khoản vay (1 cho VayTinChap)
    int Loai() const override { return 1; }
    KhoanVay* SaoChep() const override { return new VayTinChap(*this); }
    
    // Hàm nhập thông tin cho KhoanVayTinChap
    void Nhap() override { KhoanVay::Nhap(); NhapTinChap(); }
    
    // Hàm xuất thông tin cho KhoanVayTinChap
    void Xuat() const override
    {
        KhoanVay::Xuat(); XuatTinChap();
        cout << "Tien tra hang thang: " << TienTraHangThang() << " VND\n";
    }
    
    // Các toán tử so sánh cho KhoanVayTinChap
    bool operator==(const char* ma) const { return strcmp(maKV, ma) == 0; }
    bool operator!=(const char* cn) const { return strcmp(chiNhanh, cn) != 0; }
    bool operator>(const VayTinChap& x) const
    {
        if (TienTraHangThang() == x.TienTraHangThang()) return soThang > x.soThang;
        return TienTraHangThang() > x.TienTraHangThang();
    }

    VayTinChap& operator-=(float tien)
    {
        if (tien > 0)
            soTienVay = tien >= soTienVay ? 0 : soTienVay - tien;
        return *this;
    }
};

// ==================== MUC 3. LOP VAY THE CHAP ====================
//Tạo lớp khoản vay thế chấp VayTheChap kế thừa từ lớp khoản vay KhoanVay
class VayTheChap : virtual public KhoanVay
{
protected:
    double giaTriTS, tyLeToiDa;         //giá trị tài sản đảm bảo (giaTriTS), tỷ lệ cho vay tối đa tính theo % (tyLeToiDa)
    char* loaiTS;                       //loại tài sản (loaiTS).

    // Hàm nhập thông tin cho khoản vay thế chấp
    void NhapTheChap()
    {
        giaTriTS = NhapSoThuc("Gia tri tai san dam bao (VND): ");
        do
        {
            tyLeToiDa = NhapSoThuc("Ty le cho vay toi da (%): ");
            if (tyLeToiDa > 100) cout << "Ty le phai tu 0 den 100.\n";
        } while (tyLeToiDa > 100);
        NhapVaGanChuoi(loaiTS, "Loai tai san: ");
    }
    // Hàm xuất thông tin cho khoản vay thế chấp
    void XuatTheChap() const
    {
        cout << "Gia tri tai san: " << giaTriTS << " VND | Ty le toi da: " << tyLeToiDa << "%\n";
        cout << "Loai tai san: " << loaiTS << '\n';
    }

public:
    VayTheChap() : KhoanVay()
    {
        giaTriTS = 0; tyLeToiDa = 0; loaiTS = SaoChepChuoi("");
    }

    // Hàm tạo có tham số cho khoản vay thế chấp
    VayTheChap(const char* ma, const char* ten, const char* cn, const char* ngay,
               double tien, int thang, double ts, double tyLe, const char* loai)
        : KhoanVay(ma, ten, cn, ngay, tien, thang)
    {
        giaTriTS = ts >= 0 ? ts : 0;
        tyLeToiDa = tyLe >= 0 && tyLe <= 100 ? tyLe : 0;
        loaiTS = SaoChepChuoi(loai);
    }

    // Hàm tạo sao chép (sao chép chuỗi) cho khoản vay thế chấp
    VayTheChap(const VayTheChap& x) : KhoanVay(x)
    {
        giaTriTS = x.giaTriTS; tyLeToiDa = x.tyLeToiDa;
        loaiTS = SaoChepChuoi(x.loaiTS);
    }

    VayTheChap& operator=(const VayTheChap& x)
    {
        if (this != &x)
        {
            KhoanVay::operator=(x);
            giaTriTS = x.giaTriTS; tyLeToiDa = x.tyLeToiDa;
            GanChuoi(loaiTS, x.loaiTS);
        }
        return *this;
    }

    // Hàm hủy giải phóng bộ nhớ cho khoản vay thế chấp
    virtual ~VayTheChap() { delete[] loaiTS; }

    // Hàm tính tiền trả hàng tháng cho khoản vay thế chấp
    double TienTraHangThang() const override
    {
        return soTienVay / soThang + soTienVay * 0.006 + giaTriTS * 0.0001;
    }
    int Loai() const override { return 2; }
    KhoanVay* SaoChep() const override { return new VayTheChap(*this); }
    // Hàm nhập 
    void Nhap() override { KhoanVay::Nhap(); NhapTheChap(); }
    // Hàm xuất 
    void Xuat() const override
    {
        KhoanVay::Xuat(); XuatTheChap();
        cout << "Tien tra hang thang: " << TienTraHangThang() << " VND\n";
    }
};

// ==================== MUC 4. LOP VAY HON HOP ====================
// Tạo lớp khoản vay hỗn hợp VayHonHop kế thừa từ lớp khoản vay tín chấp VayTinChap và lớp khoản vay thế chấp VayTheChap.
class VayHonHop : public VayTinChap, public VayTheChap
{
public:
    //Hàm tạo mặc định
    VayHonHop() : KhoanVay(), VayTinChap(), VayTheChap() {}

    // Hàm tạo có tham số cho khoản vay hỗn hợp
    VayHonHop(const char* ma, const char* ten, const char* cn, const char* ngay,
              double tien, int thang, double lai, int diem, const char* md,
              double ts, double tyLe, const char* loai)
        : KhoanVay(ma, ten, cn, ngay, tien, thang),
          VayTinChap(ma, ten, cn, ngay, tien, thang, lai, diem, md),
          VayTheChap(ma, ten, cn, ngay, tien, thang, ts, tyLe, loai) {}

    VayHonHop(const VayHonHop& x) : KhoanVay(x), VayTinChap(x), VayTheChap(x) {}
    
    //Hàm tạo sao chép (sao chép chuỗi)
    VayHonHop& operator=(const VayHonHop& x)
    {
        if (this != &x)
        {
            KhoanVay::operator=(x);
            laiSuat = x.laiSuat; diemTD = x.diemTD;
            GanChuoi(mucDich, x.mucDich);
            giaTriTS = x.giaTriTS; tyLeToiDa = x.tyLeToiDa;
            GanChuoi(loaiTS, x.loaiTS);
        }
        return *this;
    }
    //Hàm hủy giải phóng bộ nhớ cho khoản vay hỗn hợp
    ~VayHonHop() override {}

    //Hàm tính tiền trả hàng tháng: Tiền trả hàng tháng của khoản vay hỗn hợp là Số tiền vay / Số tháng vay + Tiền lãi (tính theo lớp VayTinChap) * 0,8 + Giá trị tài sản đảm bảo * 0,01%.
    double TienTraHangThang() const override
    {
        // TienLai da ap dung giam 10% neu diemTD >= 700.
        return soTienVay / soThang + VayTinChap::TienLai() * 0.8 + giaTriTS * 0.0001;
    }
    int Loai() const override { return 3; }
    KhoanVay* SaoChep() const override { return new VayHonHop(*this); }
    // Hàm nhập 
    void Nhap() override
    {
        KhoanVay::Nhap(); // Chi nhap thong tin chung mot lan.
        NhapTinChap(); NhapTheChap();
    }
    // Hàm xuất 
    void Xuat() const override
    {
        KhoanVay::Xuat(); XuatTinChap(); XuatTheChap();
        cout << "Tien tra hang thang: " << TienTraHangThang() << " VND\n";
    }
};

// ==================== MUC 5. CAC KHUON HINH HAM ====================
// Y 4: Tim kiem phan tu theo ma da nhap (su dung toan tu ==).
template <typename T>
int TimTheoMa(const T a[], int n, const char* ma)
{
    for (int i = 0; i < n; i++)
        if (a[i] == ma) return i; // Su dung operator ==.
    return -1;
}

// Y 1: Nhap danh sach phan tu.
template <typename T>
void NhapDanhSach(T a[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "\nNhap khoan vay thu " << i + 1 << ":\n";
        do
        {
            a[i].Nhap();
            if (!conDuLieuNhap) return;
            if (TimTheoMa(a, i, a[i].GetMa()) != -1)
                cout << "Ma da ton tai. Nhap lai thong tin khoan vay!\n";
        } while (TimTheoMa(a, i, a[i].GetMa()) != -1);
    }
}

// Y 2: Hien thi danh sach phan tu.
template <typename T>
void HienThiDanhSach(const T a[], int n)
{
    if (n == 0) cout << "Danh sach rong.\n";
    for (int i = 0; i < n; i++)
    {
        cout << "\n---------- KHOAN VAY " << i + 1 << " ----------\n";
        a[i].Xuat();
    }
}

// Y 3: Hoan vi hai phan tu.
template <typename T>
void HoanVi(T& a, T& b)
{
    T tg = a; a = b; b = tg;
}

// Y 5: Dem khoan vay khong thuoc chi nhanh da nhap (su dung toan tu !=).
template <typename T>
int DemKhacChiNhanh(const T a[], int n, const char* cn)
{
    int dem = 0;
    for (int i = 0; i < n; i++)
        if (a[i] != cn) dem++; // Su dung operator !=.
    return dem;
}

// Y 6: Tim khoan vay co tien tra hang thang lon nhat (su dung toan tu >).
template <typename T>
int TimLonNhat(const T a[], int n)
{
    if (n == 0) return -1;
    int vt = 0;
    for (int i = 1; i < n; i++)
        if (a[i] > a[vt]) vt = i; // Su dung operator >.
    return vt;
}

// Y 7: Tinh tong tien tra hang thang cua cac khoan vay.
template <typename T>
double TongTienHangThang(const T a[], int n)
{
    double tong = 0;
    for (int i = 0; i < n; i++) tong += a[i].TienTraHangThang();
    return tong;
}

// Y 8: Sap xep tien tra hang thang giam dan; neu bang nhau, so sanh so thang vay (su dung toan tu >).
template <typename T>
void SapXepTienHangThangGiam(T a[], int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[j] > a[i]) HoanVi(a[i], a[j]);
}

// ==================== MUC 6. LOP PHONG TIN DUNG ====================
class PhongTinDung
{
private:
    // Quan ly mang dong cac doi tuong vay tin chap.
    VayTinChap* ds;
    int n;

public:
    PhongTinDung(int soLuong = 0)
    {
        n = soLuong > 0 ? soLuong : 0;
        ds = n > 0 ? new VayTinChap[n] : NULL;
    }
    PhongTinDung(const PhongTinDung& x)
    {
        n = x.n; ds = n > 0 ? new VayTinChap[n] : NULL;
        for (int i = 0; i < n; i++) ds[i] = x.ds[i];
    }
    PhongTinDung& operator=(const PhongTinDung& x)
    {
        if (this != &x)
        {
            VayTinChap* moi = x.n > 0 ? new VayTinChap[x.n] : NULL;
            for (int i = 0; i < x.n; i++) moi[i] = x.ds[i];
            delete[] ds; ds = moi; n = x.n;
        }
        return *this;
    }
    ~PhongTinDung() { delete[] ds; }

    // Y 1: Nhap thong tin danh sach (su dung khuon hinh ham NhapDanhSach).
    void Nhap()
    {
        int soLuong = NhapSoNguyen("So khoan vay tin chap: ", 1, 10000);
        if (!conDuLieuNhap) return;
        VayTinChap* moi = new VayTinChap[soLuong];
        NhapDanhSach(moi, soLuong);
        if (!conDuLieuNhap) { delete[] moi; return; }
        delete[] ds; ds = moi; n = soLuong;
    }
    // Y 1: Xuat thong tin danh sach (su dung khuon hinh ham HienThiDanhSach).
    void Xuat() const { HienThiDanhSach(ds, n); }

    // Y 2: Tim khoan vay theo ma (su dung khuon hinh ham TimTheoMa).
    int Tim(const char* ma) const { return TimTheoMa(ds, n, ma); }

    // Y 3: Dem khoan vay khong thuoc chi nhanh (su dung khuon hinh ham DemKhacChiNhanh).
    int Dem(const char* cn) const { return DemKhacChiNhanh(ds, n, cn); }

    // Y 5: Tinh tong tien tra hang thang (su dung khuon hinh ham TongTienHangThang).
    double Tong() const { return TongTienHangThang(ds, n); }

    // Y 6: Sap xep tien tra hang thang giam dan; neu bang nhau, so sanh so thang vay.
    // Su dung khuon hinh ham SapXepTienHangThangGiam.
    void SapXep() { SapXepTienHangThangGiam(ds, n); }
    int LonNhat() const { return TimLonNhat(ds, n); }
    int SoLuong() const { return n; }
    const VayTinChap* Lay(int i) const { return i >= 0 && i < n ? &ds[i] : NULL; }

    // Y 4: Tat toan mot phan khoan vay theo ma (su dung toan tu -=).
    bool TatToan(const char* ma, float tien)
    {
        int vt = Tim(ma);
        if (vt == -1 || tien < 0) return false;
        ds[vt] -= tien;
        return true;
    }

    // Câu 9: Du lieu mau rieng cho phong tin dung.
    void TaoDuLieuMau()
    {
        delete[] ds; n = 6; ds = new VayTinChap[n];
        ds[0] = VayTinChap("TC01", "Nguyen Van An", "Ha Noi", "01/11/2026",
                              120000000, 12, 12, 750, "Tieu dung");
        ds[1] = VayTinChap("TC02", "Tran Thi Binh", "TP HCM", "02/11/2026",
                              240000000, 24, 12, 650, "Kinh doanh");
        ds[2] = VayTinChap("TC03", "Le Van Cuong", "Da Nang", "03/11/2026",
                              60000000, 12, 10, 700, "Hoc tap");
        ds[3] = VayTinChap("TC04", "Pham Thi Dung", "Ha Noi", "04/11/2026",
                              180000000, 36, 12, 690, "Sua nha");
        ds[4] = VayTinChap("TC05", "Hoang Van Em", "TP HCM", "05/11/2026",
                              120000000, 24, 12, 650, "Mua xe");
        ds[5] = VayTinChap("TC06", "Vu Thi Giang", "Da Nang", "06/11/2026",
                              120000000, 12, 24, 650, "Kinh doanh");
    }
};

// ==================== MUC 7. KHUON HINH LOP DANH SACH ====================
// Ket hop mang dong (Lab 2), da hinh (Lab 6), khuon hinh lop (Lab 7).
// Trong bai nay T la KhoanVay; cac phan tu duoc tao bang new lop con.
// Dung DanhSach<KhoanVay> de giu du ba loai, khong mat du lieu lop con.
template <typename T>
class DanhSach
{
private:
    T** ds;
    int n;

public:
    // Y 1: Ham tao danh sach.
    DanhSach() { ds = NULL; n = 0; }
    // Y 2: Ham tao sao chep.
    DanhSach(const DanhSach& x)
    {
        n = x.n; ds = n > 0 ? new T*[n] : NULL;
        for (int i = 0; i < n; i++) ds[i] = x.ds[i]->SaoChep();
    }
    DanhSach& operator=(const DanhSach& x)
    {
        if (this != &x)
        {
            T** moi = x.n > 0 ? new T*[x.n] : NULL;
            for (int i = 0; i < x.n; i++) moi[i] = x.ds[i]->SaoChep();
            XoaTatCa();
            ds = moi; n = x.n;
        }
        return *this;
    }
    // Y 3: Ham huy; XoaTatCa giai phong cac phan tu va mang dong.
    ~DanhSach() { XoaTatCa(); }

    void XoaTatCa()
    {
        for (int i = 0; i < n; i++) delete ds[i];
        delete[] ds; ds = NULL; n = 0;
    }
    int SoLuong() const { return n; }
    const T* Lay(int i) const { return i >= 0 && i < n ? ds[i] : NULL; }
    bool CoMa(const char* ma) const
    {
        for (int i = 0; i < n; i++)
            if (strcmp(ds[i]->GetMa(), ma) == 0) return true;
        return false;
    }

    // Y 4: Them phan tu vao cuoi danh sach.
    bool Them(const T& x)
    {
        if (CoMa(x.GetMa())) return false;
        T* banSao = x.SaoChep();
        T** moi = new T*[n + 1];
        for (int i = 0; i < n; i++) moi[i] = ds[i];
        moi[n] = banSao;
        delete[] ds; ds = moi; n++;
        return true;
    }
    // Y 5: Hien thi cac phan tu.
    void HienThi() const
    {
        if (n == 0) cout << "Danh sach rong.\n";
        for (int i = 0; i < n; i++)
        {
            cout << "\n---------- KHOAN VAY " << i + 1 << " ----------\n";
            ds[i]->Xuat(); // Goi dung phuong thuc cua lop thuc te.
        }
    }
    // Y 6: Tinh tong tien tra hang thang cua cac phan tu.
    double Tong() const
    {
        double tong = 0;
        for (int i = 0; i < n; i++) tong += ds[i]->TienTraHangThang();
        return tong;
    }
    // Y 7: Tim phan tu co tien tra hang thang nho nhat.
    const T* NhoNhat() const
    {
        if (n == 0) return NULL;
        int vt = 0;
        for (int i = 1; i < n; i++)
            if (ds[i]->TienTraHangThang() < ds[vt]->TienTraHangThang()) vt = i;
        return ds[vt];
    }
    // Y 8: Dem so phan tu theo loai duoc chon.
    int DemTheoLoai(int loai) const
    {
        int dem = 0;
        for (int i = 0; i < n; i++)
            if (ds[i]->Loai() == loai) dem++;
        return dem;
    }
    // Y 9: Tinh trung binh tien tra hang thang theo loai duoc chon.
    double TrungBinhTheoLoai(int loai) const
    {
        double tong = 0;
        int dem = 0;
        for (int i = 0; i < n; i++)
            if (ds[i]->Loai() == loai)
            {
                tong += ds[i]->TienTraHangThang(); dem++;
            }
        return dem > 0 ? tong / dem : 0;
    }
    // Y 10: Sap xep danh sach theo so tien vay giam dan.
    void SapXepSoTienVayGiam()
    {
        for (int i = 0; i < n - 1; i++)
            for (int j = i + 1; j < n; j++)
                if (ds[j]->GetSoTienVay() > ds[i]->GetSoTienVay())
                    HoanVi(ds[i], ds[j]);
    }
};

// Câu 9: Du lieu mau gom 6 khoan vay, du 3 loai.
void TaoMauHonHop(DanhSach<KhoanVay>& ds)
{
    ds.XoaTatCa();
    ds.Them(VayTinChap("TC01", "Nguyen Van An", "Ha Noi", "01/11/2026",
                      120000000, 12, 12, 750, "Tieu dung"));
    ds.Them(VayTinChap("TC02", "Tran Thi Binh", "TP HCM", "02/11/2026",
                      240000000, 24, 12, 650, "Kinh doanh"));
    ds.Them(VayTheChap("TH01", "Le Van Cuong", "Da Nang", "03/11/2026",
                      600000000, 60, 1000000000, 70, "Nha dat"));
    ds.Them(VayTheChap("TH02", "Pham Thi Dung", "Ha Noi", "04/11/2026",
                      360000000, 36, 600000000, 80, "Can ho"));
    ds.Them(VayHonHop("HH01", "Hoang Van Em", "TP HCM", "05/11/2026",
                     300000000, 30, 12, 720, "Kinh doanh", 500000000, 80, "Nha dat"));
    ds.Them(VayHonHop("HH02", "Vu Thi Giang", "Da Nang", "06/11/2026",
                     480000000, 48, 10, 680, "San xuat", 800000000, 75, "Nha xuong"));
}

// ==================== MUC 8. CHUONG TRINH VA CAC MENU ====================
// MUC 8a: Menu phong tin dung.
void MenuPhongTinDung(PhongTinDung& phong)
{
    while (true)
    {
        cout << "\n========== PHONG TIN DUNG =========="
             << "\n1. Nhap danh sach vay tin chap"
             << "\n2. Hien thi danh sach"
             << "\n3. Tim khoan vay theo ma"
             << "\n4. Dem khoan vay khac chi nhanh"
             << "\n5. Tat toan mot phan"
             << "\n6. Tong tien tra hang thang"
             << "\n7. Sap xep tien tra hang thang giam dan"
             << "\n8. Khoan vay co tien tra hang thang lon nhat"
             << "\n9. Nap lai 6 khoan vay tin chap mau"
             << "\n0. Ve menu chinh\n";
        int chon = NhapSoNguyen("Chon: ", 0, 9);
        if (!conDuLieuNhap) return;
        if (chon == 0) return;
        if (chon == 1) phong.Nhap();
        else if (chon == 2) phong.Xuat();
        else if (chon == 3)
        {
            char ma[256];
            NhapChuoi("Ma can tim: ", ma, 256);
            if (!conDuLieuNhap) return;
            int vt = phong.Tim(ma);
            if (vt == -1) cout << "Khong tim thay khoan vay.\n";
            else phong.Lay(vt)->Xuat();
        }
        else if (chon == 4)
        {
            char cn[256];
            NhapChuoi("Chi nhanh: ", cn, 256);
            if (!conDuLieuNhap) return;
            cout << "So khoan vay khong thuoc chi nhanh nay: " << phong.Dem(cn) << '\n';
        }
        else if (chon == 5)
        {
            char ma[256];
            NhapChuoi("Ma can tat toan: ", ma, 256);
            if (!conDuLieuNhap) return;
            int vt = phong.Tim(ma);
            if (vt == -1) cout << "Khong tim thay khoan vay.\n";
            else
            {
                // De quy dinh operator -= (float), doi so cung dung float.
                float tien = NhapSoThuc("So tien tat toan (VND): ");
                if (!conDuLieuNhap) return;
                phong.TatToan(ma, tien);
                cout << "Thong tin sau tat toan:\n";
                phong.Lay(vt)->Xuat();
            }
        }
        else if (chon == 6) cout << "Tong tien tra hang thang: " << phong.Tong() << " VND\n";
        else if (chon == 7)
        {
            phong.SapXep();
            cout << "Da sap xep; neu bang tien thi so thang lon hon dung truoc.\n";
            phong.Xuat();
        }
        else if (chon == 8)
        {
            int vt = phong.LonNhat();
            if (vt == -1) cout << "Danh sach rong.\n";
            else phong.Lay(vt)->Xuat();
        }
        else if (chon == 9)
        {
            phong.TaoDuLieuMau(); cout << "Da nap 6 khoan vay tin chap mau.\n";
        }
    }
}

// MUC 8b: Menu danh sach ba loai khoan vay.
void MenuDanhSach(DanhSach<KhoanVay>& ds)
{
    while (true)
    {
        cout << "\n========== QUAN LY BA LOAI KHOAN VAY =========="
             << "\n1. Them khoan vay"
             << "\n2. Hien thi danh sach"
             << "\n3. Tong tien tra hang thang"
             << "\n4. Khoan vay co tien tra hang thang nho nhat"
             << "\n5. Dem khoan vay theo loai"
             << "\n6. Trung binh tien tra hang thang theo loai"
             << "\n7. Sap xep so tien vay giam dan"
             << "\n8. Nap lai 6 khoan vay mau du 3 loai"
             << "\n0. Ve menu chinh\n";
        int chon = NhapSoNguyen("Chon: ", 0, 8);
        if (!conDuLieuNhap) return;
        
        if (chon == 0) return;                  // Y 8: Thoat menu danh sach, tro ve menu chinh.

        // Y 1: Chon loai va them khoan vay.
        if (chon == 1)
        {
            int loai = ChonLoai();
            if (!conDuLieuNhap) return;
            KhoanVay* p = NULL;
            if (loai == 1) p = new VayTinChap();
            else if (loai == 2) p = new VayTheChap();
            else p = new VayHonHop();
            p->Nhap();
            if (!conDuLieuNhap) { delete p; return; }
            if (ds.Them(*p)) cout << "Da them khoan vay.\n";
            else cout << "Ma khoan vay da ton tai. Khong them!\n";
            delete p;
        }

        // Y 2: Hien thi danh sach.
        else if (chon == 2) ds.HienThi();

        // Y 3: Tinh tong tien tra hang thang.
        else if (chon == 3) cout << "Tong tien tra hang thang: " << ds.Tong() << " VND\n";

        // Y 4: Tim khoan vay co tien tra hang thang nho nhat.
        else if (chon == 4)
        {
            const KhoanVay* p = ds.NhoNhat();
            if (p == NULL) cout << "Danh sach rong.\n";
            else p->Xuat();
        }

        // Y 5: Dem khoan vay theo loai nhap tu ban phim.
        else if (chon == 5)
        {
            int loai = ChonLoai();
            if (!conDuLieuNhap) return;
            cout << "So khoan vay loai " << TenLoai(loai) << ": " << ds.DemTheoLoai(loai) << '\n';
        }

        // Y 6: Tinh trung binh tien tra hang thang theo loai.
        else if (chon == 6)
        {
            int loai = ChonLoai();
            if (!conDuLieuNhap) return;
            if (ds.DemTheoLoai(loai) == 0) cout << "Khong co khoan vay thuoc loai nay.\n";
            else cout << "Trung binh tien tra hang thang: " << ds.TrungBinhTheoLoai(loai) << " VND\n";
        }

        // Y 7: Sap xep danh sach theo so tien vay giam dan.
        else if (chon == 7) { ds.SapXepSoTienVayGiam(); ds.HienThi(); }
        else if (chon == 8)
        {
            TaoMauHonHop(ds); cout << "Da nap 6 khoan vay mau, moi loai 2 khoan.\n";
        }
    }
}

// Ham main dieu khien menu chinh.
int main()
{
    cout << fixed << setprecision(2);
    // MUC 8a: Tao phong tin dung; so luong n duoc nhap trong menu phong.
    PhongTinDung phong;
    // Tao danh sach quan ly ba loai khoan vay.
    DanhSach<KhoanVay> ds;
    cout << "DE 24 - HE THONG QUAN LY KHOAN VAY NGAN HANG\n";
    cout << "Don vi tien: VND. Lai suat: %/nam. Ngay vay: dd/mm/yyyy.\n";
    cout << "Hai danh sach duoc quan ly rieng. Du lieu chi luu trong phien chay.\n";
    while (true)
    {
        cout << "\n========== MENU CHINH =========="
             << "\n1. Quan ly phong tin dung (vay tin chap)"
             << "\n2. Quan ly danh sach du 3 loai khoan vay"
             << "\n3. Nap du lieu mau cho ca hai danh sach"
             << "\n0. Thoat\n";
        int chon = NhapSoNguyen("Chon: ", 0, 3);
        if (!conDuLieuNhap) break;
        if (chon == 0) break;
        if (chon == 1) MenuPhongTinDung(phong);
        else if (chon == 2) MenuDanhSach(ds);
        else
        {
            phong.TaoDuLieuMau(); TaoMauHonHop(ds);
            cout << "Da nap 6 vay tin chap vao phong tin dung va 6 vay du 3 loai vao danh sach.\n";
        }
    }
    cout << "Da ket thuc chuong trinh.\n";
    return 0;
}




/*
g++ -std=c++17 "QuanLyKhoanVay.cpp" -o "QuanLyKhoanVay.exe"
.\QuanLyKhoanVay.exe
*/