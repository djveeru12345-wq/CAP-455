#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <list>
#include <algorithm>
#include <stdexcept>
#include <limits>
#include <iomanip>
using namespace std;

struct TruckRecord {
    int id;
    char name[40], location[40], menu[40];
    float price;
    char status;
};

class FoodTruck {
protected:
    TruckRecord r{};
    static int cnt;
public:
    FoodTruck() = default;
    FoodTruck(TruckRecord a) : r(a) {}
    FoodTruck(const FoodTruck &t) = default;
    FoodTruck &operator=(const FoodTruck &t) = default;
    virtual ~FoodTruck() = default;
    int getId() const { return r.id; }
    char getStatus() const { return r.status; }
    TruckRecord record() const { return r; }
    static int getCount() { return cnt; }
    static void setCount(int n) { cnt = n; }
    operator int() const { return r.id; }
    bool operator==(const FoodTruck &t) const { return r.id == t.r.id; }
    bool operator<(const FoodTruck &t) const { return r.price < t.r.price; }
    FoodTruck operator+(float p) const {
        FoodTruck t(*this);
        if (p >= 0) t.r.price += p;
        return t;
    }
    friend ostream &operator<<(ostream &out, const FoodTruck &t) {
        const auto &a = t.r;
        return out << a.id << " | " << a.name << " | " << a.location
                   << " | " << a.menu << " | " << a.price << " | " << a.status;
    }
    friend istream &operator>>(istream &in, FoodTruck &t) {
        auto &a = t.r;
        cout << "ID: "; in >> a.id;
        cout << "Name: "; in >> ws; in.getline(a.name, 40);
        cout << "Location: "; in.getline(a.location, 40);
        cout << "Menu: "; in.getline(a.menu, 40);
        cout << "Price: "; in >> a.price;
        cout << "Status (A/C): "; in >> a.status;
        if (!in || a.id <= 0 || !a.name[0] || !a.location[0] || !a.menu[0]
            || !(a.price >= 0 && a.price <= 1000000)
            || (a.status != 'A' && a.status != 'C'))
            throw runtime_error("Invalid details");
        return in;
    }
    virtual void display() const { cout << *this << '\n'; }
};
int FoodTruck::cnt = 0;

class VegTruck : public FoodTruck {
public:
    VegTruck(const FoodTruck &t) : FoodTruck(t) {}
    void display() const override { cout << "Veg: "; FoodTruck::display(); }
};
class NonVegTruck : public FoodTruck {
public:
    NonVegTruck(const FoodTruck &t) : FoodTruck(t) {}
    void display() const override { cout << "Non-Veg: "; FoodTruck::display(); }
};

template<class T> class RecordStore {
public:
    vector<T> records;
    void add(const T &t) { records.push_back(t); }
};
template<class T> T readValue(string prompt) {
    T x;
    cout << prompt;
    if (!(cin >> x)) throw runtime_error("Invalid input");
    return x;
}
template<class C> void printRecords(const C &records) {
    if (records.empty()) cout << "No records\n";
    for (const auto &t : records) t.display();
}

const string file = "foodtruck.dat";
vector<FoodTruck> loadRecords() {
    ifstream f(file, ios::binary);
    if (!f) throw runtime_error("Cannot open data file");
    RecordStore<FoodTruck> store;
    TruckRecord r;
    while (f.read(reinterpret_cast<char*>(&r), sizeof(r))) store.add(FoodTruck(r));
    if (!f.eof() || f.bad() || f.gcount()) throw runtime_error("Invalid data file");
    FoodTruck::setCount(store.records.size());
    return store.records;
}
void saveRecords(const vector<FoodTruck> &v, string path) {
    ofstream f(path, ios::binary | ios::trunc);
    for (const auto &t : v) {
        TruckRecord r = t.record();
        f.write(reinterpret_cast<char*>(&r), sizeof(r));
    }
    f.close();
    if (!f) throw runtime_error("File write failed");
}
int searchRecord(const vector<FoodTruck> &v, int id) {
    for (int i = 0; i < (int)v.size(); i++)
        if (v[i].getId() == id) return i;
    return -1;
}
void conceptDemo() {
    FoodTruck t(TruckRecord{700,"Sample","Campus","Sandwich",50,'A'}), copy(t);
    FoodTruck *p = new VegTruck(t);
    p->display(); delete p;
    NonVegTruck(t).display();
    cout << "Copy equal: " << (t == copy) << "\nPrice increased: " << t + 10.0f
         << "\nConverted ID: " << static_cast<int>(t) << '\n';
}
int main() {
    ofstream start(file, ios::binary | ios::app);
    if (!start) { cout << "Cannot create file\n"; return 1; }
    start.close();
    int ch = 0;
    do {
        cout << "\n1.Add 2.Display 3.Search 4.Update 5.Delete 6.OOP Demo\n"
             << "7.Sort 8.Active 9.Export CSV 10.Backup 11.Exit\n";
        try {
            ch = readValue<int>("Choice: ");
            if (ch == 11) break;
            auto v = loadRecords();
            int i = -1;
            if (ch == 3 || ch == 4 || ch == 5) {
                i = searchRecord(v, readValue<int>("ID: "));
                if (i == -1) throw runtime_error("Record not found");
            }
            FoodTruck t;
            switch (ch) {
                case 1:
                    cin >> t;
                    if (searchRecord(v,t.getId()) != -1) throw runtime_error("Duplicate ID");
                    v.push_back(t); saveRecords(v,file); cout << "Added\n"; break;
                case 2: printRecords(v); break;
                case 3: {
                    ifstream f(file, ios::binary);
                    TruckRecord r;
                    f.seekg(i * sizeof(r));
                    if (!f.read(reinterpret_cast<char*>(&r),sizeof(r))) throw runtime_error("Read failed");
                    FoodTruck(r).display(); break;
                }
                case 4: {
                    v[i].display(); cin >> t;
                    if (t.getId() != v[i].getId()) throw runtime_error("ID cannot change");
                    fstream f(file,ios::binary | ios::in | ios::out);
                    TruckRecord r = t.record();
                    f.seekp(i * sizeof(r)); f.write(reinterpret_cast<char*>(&r),sizeof(r));
                    f.close(); if (!f) throw runtime_error("Update failed");
                    cout << "Updated\n"; break;
                }
                case 5:
                    if (readValue<char>("Delete (Y/N)? ") == 'Y') {
                        v.erase(v.begin()+i); saveRecords(v,file); cout << "Deleted\n";
                    } break;
                case 6: conceptDemo(); break;
                case 7: sort(v.begin(),v.end()); printRecords(v); break;
                case 8: {
                    list<FoodTruck> active;
                    for (const auto &a : v) if (a.getStatus() == 'A') active.push_back(a);
                    cout << "Total: " << FoodTruck::getCount() << " Active: " << active.size()
                         << " Closed: " << v.size()-active.size() << '\n';
                    printRecords(active); break;
                }
                case 9: {
                    ofstream f("foodtruck.csv");
                    f << "ID,Name,Location,Menu,Price,Status\n";
                    for (const auto &a : v) {
                        auto r = a.record();
                        auto csv = [](string s) { string x="\""; for(char c:s) { if(c=='\"') x+='\"'; x+=c; } return x+'\"'; };
                        f << r.id << ',' << csv(r.name) << ',' << csv(r.location) << ','
                          << csv(r.menu) << ',' << r.price << ',' << r.status << '\n';
                    }
                    f.close(); if (!f) throw runtime_error("Export failed");
                    cout << "Exported\n"; break;
                }
                case 10: saveRecords(v,"foodtruck_backup.dat"); cout << "Backup saved\n"; break;
                default: throw runtime_error("Invalid choice");
            }
        } catch (const exception &e) {
            cout << e.what() << '\n';
            if (cin.eof() || cin.bad()) break;
            if (cin.fail()) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); }
        }
    } while (ch != 11);
}
