#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

struct Directory{
    string company;
    string owner;
    string number;
    string addres;
    string type;
};

class DB{
private:
    vector<Directory> db;
public:
    void save(){
        ofstream fout("file.txt");
        if (fout.is_open()){
            cout << "File was opened!" << endl;
            
            for (int i=0; i<db.size(); i++){
                fout << db[i].company << "," << db[i].owner << "," << db[i].number << "," << db[i].addres << "," << db[i].type<< endl;
            }
            cout << "Everything was saved!" << endl;
            fout.close();
        }else{cout << "File wasn't opened!" << endl;}
    }
    void read(){
        db.clear();
        ifstream fin("file.txt");
        string line;
        Directory temp;
        
        while(getline(fin, line)){
            
            stringstream ss(line);
            string company;
            string owner;
            string number;
            string addres;
            string type;
            
            getline(ss, company, ',');
            getline(ss, owner, ',');
            getline(ss, number, ',');
            getline(ss, addres, ',');
            getline(ss, type);
            
            temp.company = company;
            temp.owner = owner;
            temp.number = number;
            temp.addres = addres;
            temp.type = type;
            
            db.push_back(temp);
        }
    }
    
    void add(const string& company,
             const string& owner,
             const string& number,
             const string& addres,
             const string& type){
        Directory temp;
        
        temp.company = company;
        temp.owner = owner;
        temp.number = number;
        temp.addres = addres;
        temp.type = type;
        
        db.push_back(temp);
    }
    
    void searchByCompany(const string& name){
        for (const Directory& obj : db){
            if (obj.company == name){
                cout << obj.company << ", " << obj.owner << ", " << ", " << obj.number << ", " << obj.addres << ", " << obj.type << ", " << endl;
            }
        }
    }
    
    void searchByOwner(const string& name){
        for (const Directory& obj : db){
            if (obj.owner == name){
                cout << obj.company << ", " << obj.owner << ", " << ", " << obj.number << ", " << obj.addres << ", " << obj.type << ", " << endl;
            }
        }
    }
    
    void searchByNumber(const string& name){
        for (const Directory& obj : db){
            if (obj.number == name){
                cout << obj.company << ", " << obj.owner << ", " << ", " << obj.number << ", " << obj.addres << ", " << obj.type << ", " << endl;
            }
        }
    }
    
    void searchByType(const string& name){
        for (const Directory& obj : db){
            if (obj.type == name){
                cout << obj.company << ", " << obj.owner << ", " << ", " << obj.number << ", " << obj.addres << ", " << obj.type << ", " << endl;
            }
        }
    }
    
    void print(){
        for (const Directory& obj : db){
            cout << obj.company << ", " << obj.owner << ", " << ", " << obj.number << ", " << obj.addres << ", " << obj.type << ", " << endl;
        }
    }
    void clearFile() {
        ofstream fs("file.txt");

        if (fs.is_open()) {
            fs.close();
        } else {
            cerr << "Sth was wrong!" << endl;
        }
    }
};

int main() {
    DB directoryDB;
    
    // 1. Читаємо дані з файлу (якщо є)
    directoryDB.read();

    // 2. Додаємо нові записи
    directoryDB.add("Tesla Motors", "Elon Musk", "+1-420-911", "Palo Alto", "Tech");
    directoryDB.add("My Local Store", "John Doe", "044-12345", "Kyiv Main St", "Retail");
    directoryDB.save();
    
    // 3. Перевіряємо пошук
    cout << "Fuctions: search" << endl;
    directoryDB.searchByOwner("Elon Musk");
    directoryDB.searchByType("Retail");

    // 4. Виводимо всі записи
    cout << "All info" << endl;
    directoryDB.print();
    
    // 5. Очищаємо файл:
    int a;
    cout << "If you want to delete all info in the file, write 1. In other case- 2" << endl;
    cin >> a;
    if(a==1){
        directoryDB.clearFile();
    }else{
        return 01;
    }

    return 0;
}
