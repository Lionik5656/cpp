#include<iostream>
#include<string>
#include <fstream>

using namespace std;

class K1{
private:
    string w1;
    string *w2;
    double w3;
public:
    K1(): w1("Brak"), w2(new string("Brak")), w3(0.0) {}
    K1(const string& w1, const string& w2, double w3): w1(w1),w2(new string(w2)),w3(w3){}
    K1(const K1& otr): w1(otr.w1), w2(new string(*(otr.w2))), w3(otr.w3) {}
    ~K1() {delete w2;}

    friend ostream& operator<<(ostream& os, const K1& obj){
        os << "w1: " << obj.w1 << ", w2: " << *(obj.w2) << ", w3: " << obj.w3 << endl;
        return os;
    }

    K1 operator-(double value) const {
        K1 result(*this);
        result.w3 -= value;
        return result;
    }
    K1& operator-= (double value){
        w3 -= value;
        return *this;
    }
    K1& operator+=(double value){
        w3 += value;
        return *this;
    }
    K1& operator=(const K1& otr){
        if(this == &otr) return *this;
        w1 = otr.w1;
        w3 = otr.w3;
        delete w2;
        w2 = new string(*(otr.w2));
        return *this;
    }

    friend istream& operator>>(istream& is, K1& obj){
        is >> obj.w1 >> *(obj.w2) >> obj.w3;
        return is;
    }
    
    friend K1 operator+(const K1& obj,const string& str){
        return K1(obj.w1, *(obj.w2) + str, obj.w3);
    }
    friend K1 operator+(const string& str,const K1& obj){
        return K1(str + obj.w1, *(obj.w2), obj.w3);
    }
    
};

class K2{
private:
    K1 ob1;
public:
    K2(): ob1() {}
    K2(const string& w1, const string& w2,double w3): ob1(w1,w2,w3){}
    K2(const K2& otr): ob1(otr.ob1){}

    friend ostream& operator<<(ostream& os, const K2& obj){
        os << obj.ob1;
        return os;
    }
    
    K2 operator-(double value) const {
        K2 result(*this);
        result.ob1 -= value;
        return result;
    }

    K2& operator=(const K2& otr){
        if(this == &otr) return *this;
        ob1 = otr.ob1;
        return *this;
    }

    friend istream& operator>>(istream& is,K2& obj){
        is >> obj.ob1;
        return is;
    }
    K2& operator+=(double value){
        ob1 += value;
        return *this;
    }
    K2 operator+(const string& str) const {
        K2 result(*this);
        result.ob1 = result.ob1 + str;
        return result;
    }

    friend K2 operator+(const string& str, const K2& obj) {
        K2 result(obj);
        result.ob1 = str + result.ob1;
        return result;
    }
    
    
};



int main(){
    K2 ob1,ob2;
    const K2 *wsk1 = new K2("Kawa","z mlekiem", 4.50);
    const K2 ob3(*wsk1);
    delete wsk1;
    wsk1 = 0; // nullptr
    const K2 *wsk2 = new K2(ob3);
    ob2 =*wsk2;
    cout << ob1 << *wsk2;
    delete wsk2;
    wsk2 = 0; // nullptr
    cout << ob2;
    cout << (ob2 - 1.25);
  //  cout << ob2;
    cout << "*********** 3 ************" << endl;
    K2 tab[4];
    ifstream plik("dane.txt");
    if(plik.good()){
        for(int i {0}; i <4; i++) plik >> tab[i];
    }
    for(int i {0}; i <4; i++) {
        tab[i] += 1;
        cout << tab[i];
    }
    cout << "*********** 4 ************" << endl;
    tab[1] = tab[1] + "with sugar";
    tab[2] = "hot " + tab[3];
    for(int i {0}; i <4; i++) cout << tab[i];
    cout << "*********** 5 ************" << endl;
    return 0;

}