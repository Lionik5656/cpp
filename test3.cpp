#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class K1{
private:
string * p1;
public: 
    K1(): p1(new string("Brak")){}
    K1(const string& str): p1(new string(str)){}
    K1(const K1& otr): p1(new string(*(otr.p1))){}

    ~K1(){
        delete p1;
    }

    friend ostream& operator<<(ostream& os,const K1& obj){
        os << *(obj.p1);
        return os;
    }

    K1& operator=(const K1& otr){
        if(this == &otr) return *this;
        delete p1;
        p1 = new string(*(otr.p1));
        return *this;
    }

    friend istream& operator>>(istream& is, K1& obj){
        is >> *(obj.p1);
        return is;
    }
    friend K1 operator+(const K1& obj, const string& str){
        return K1(*(obj.p1) + str);
    }
     friend K1 operator+(const string& str, const K1& obj){
        return K1(str + *(obj.p1));
    }
};

class K2{
private:
    K1 txt[2];
    int w2;
public:
    K2(): txt(),w2(0){}
    K2(const string& w1, const string& w2,const int& w3): txt{w1,w2},w2(w3){}
    K2(const K2& otr): txt{otr.txt[0],otr.txt[1]},w2(otr.w2){}

    friend ostream& operator<<(ostream& os,const K2& obj){
        os << obj.txt[0] << "\t" << obj.txt[1] << "\t" << obj.w2 << endl;
        return os;
    }

    K2& operator=(const K2& otr){
        if(this ==&otr) return *this;
        txt[0] = otr.txt[0];
        txt[1] = otr.txt[1];
        w2 = otr.w2;
        return *this;
    }

    K2 operator+(double value) const{
        K2 result(*this);
        result.w2 += value;
        return result;
    }

    friend istream& operator>>(istream& is, K2& obj){
        is >> obj.txt[0] >> obj.txt[1] >> obj.w2;
        return is;
    }
    
    friend K2 operator+(const K2& obj, const string& str){
        K2 result(obj);
        result.txt[1] = result.txt[1] + str;
        return result;
    }
     friend K2 operator+(const string& str, const K2& obj){
        K2 result(obj);
        result.txt[1] = str + result.txt[1];
        return result;
    }

    K2& operator+=(double value){
        w2 += value;
        return *this;
    }
};



int main(){
    K2 ob1,ob2;
    const K2 *wsk1 = new K2("Alla","Koala",15);
    const K2 ob3(*wsk1);
    delete wsk1;
    wsk1 = 0; // nullptr
    const K2 *wsk2 = new K2(ob3);
    ob2 = *wsk2;
    cout << ob1<< *wsk2;
    delete wsk2;
    wsk2 = 0; // nullptr
    cout << ob2;
    cout << (ob2 + 10);
   
    cout << "*********** 3 ****************" << endl;
    K2 tab[4];

    ifstream plik("dane.txt");
    if(plik.good()){
        for(int i {0}; i < 4; i++){
            plik >> tab[i];
        }
    }else{
        cout << "Nie można otworzyć pliku!" << endl;
        return 1;
    }
    for(int i {0}; i < 4; i++){
        tab[i] += 1;
        cout << tab[i];
    }
    cout << "*********** 4 ****************" << endl;

    tab[1] = tab[1] + " Kowalska";
    tab[3] = "Bocian " + tab[3];
    for(int i {0}; i < 4; i++){
        cout << tab[i];
    }

    cout << "*********** 5 ****************" << endl;
     return 0;
}