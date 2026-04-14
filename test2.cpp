#include<iostream>
#include<string>
#include <fstream>

using namespace std;


class K1{
private:
    string *w1;
public:
    K1(): w1(new string[2]{"Brak", "Brak"}){}    
    K1(const string& w1,const string& w2) : w1(new string[2]{w1,w2}){}
    K1(const K1& otr) : w1(new string[2]{otr.w1[0], otr.w1[1]}){}



    ~K1() { 
        delete[] w1;
        w1 = nullptr; // nullptr
    }

    friend ostream& operator<<(ostream& os, const K1& obj){
        os << obj.w1[0] << "\t" << obj.w1[1];
        return os;
    }

    K1& operator=(const K1& otr){
        if(this == &otr) return *this;
        delete[] w1;
        w1 = new string[2]{otr.w1[0], otr.w1[1]};
        return *this;
    }

    friend istream& operator>>(istream& is, K1& obj){
        is >> obj.w1[0] >> obj.w1[1];
        return is;
    }

    friend K1 operator+(const K1& obj,const string& str){
        return K1(obj.w1[0], obj.w1[1] + str);
    }
    friend K1 operator+(const string& str, const K1& obj){
        return K1(str + obj.w1[0], obj.w1[1]);
    }



   
};

class K2{
private:
K1 w1;
double w2;
public:
    K2(): w1(),w2(0.0){}
    K2(const string&  w1, const string& w2, const double& w3): w1(w1,w2),w2(w3){}
    K2(const K2& otr): w1(otr.w1), w2(otr.w2){}
    

    friend ostream& operator<<(ostream& os,const K2& obj){
        os << obj.w1 << "\t" << obj.w2 << endl;
        return os;
    }

    K2& operator=(const K2& otr){
        if(this ==&otr) return *this;
        w1 = otr.w1;
        w2 = otr.w2;
        return *this;
    }
    K2 operator-(double value) const{
        K2 result(*this);
        result.w2 -= value;
        return result;
    }

    friend istream& operator>>(istream& is,K2& obj){
        is >> obj.w1 >> obj.w2;
        return is;
    }
    K2& operator+=(double value){
        w2 += value;
        return *this;
    }

    friend K2 operator+(const string&str, const K2& obj){
        K2 result(obj);
        result.w1 = str + result.w1;
        return result;
    }
    friend K2 operator+(const K2& obj, const string& str){
        K2 result(obj);
        result.w1 = result.w1 + str;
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
    ob2 = *wsk2;
    cout << ob1 << *wsk2;
    delete wsk2;
    wsk2 = 0; // nullptr
    cout << ob2;
    cout << (ob2 - 1.25);
    cout << "*********** 3 ****************" << endl;
    K2 tab[4];
    ifstream plik("dane.txt");
    if(plik.good()){
        for(int i=0; i<4; i++){
            plik >> tab[i];
        }
    } else {
        cout << "Nie można otworzyć pliku!" << endl;
    }
    for (int i=0; i<4; i++){
        tab[i] += 1;
        cout << tab[i];
    }
    cout << "*********** 4 ****************" << endl;

    tab[1] = tab[1] + " - promocja!";
    tab[3] = "Nowosc! " + tab[2];
    for (int i=0; i<4; i++){
        cout << tab[i];
    }
    cout << "*********** 5 ****************" << endl;
}