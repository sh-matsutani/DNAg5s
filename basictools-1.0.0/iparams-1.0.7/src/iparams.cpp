
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

#include "iparams.h" 
using namespace input;


void iparams::get(const bool& debug) {
    if (debug) cout << "file_ = " << file_ << endl;
    ifstream from(file_.c_str());
    char ch;
    while(from.get(ch)) {
        cont_.text() += ch;
        if (debug) cout << ch;
        if (ch == EOF) break;
    }
    if (debug) cout << "get  " << file_ << endl;
    if (!from.eof()) {
       if (debug) cout << "error" << file_ << endl;
    }
    from.close();
}

void iparams::print(const bool& debug) {
    if (debug) {
        cout << "/////////////////////////////////////////////////";
            cout <<  endl;
        cout << "////////This is your input file//////////////////";
            cout <<  endl;
        cout << "/////////////////////////////////////////////////";
            cout <<  endl;
        cout << cont_.text() << endl;
        cout << "/////////////////////////////////////////////////";
            cout <<  endl;
        cout << "////////This was your input file/////////////////";
            cout <<  endl;
        cout << "/////////////////////////////////////////////////";
            cout <<  endl;
    }
} 

bool iparams::erase(){
    string::size_type st1 = cont_.text().find("//"); 
    string::size_type ed1 = 0; 
    if (st1 != string::npos) {
        if (st1 != 0) {
            cont_.subtext() = cont_.text().substr(ed1, st1-ed1);
        }
        while(st1 != string::npos){
            ed1 = cont_.text().find('\n', st1); 
            st1 = cont_.text().find("//", ed1); 
            cont_.subtext() += cont_.text().substr(ed1 + 1, st1-ed1-1);
            //if (_text_->at(st1 - 1) != '\n') {
            //    *_subtext_ += "\n";
            //}
        }
        cont_.text() = cont_.subtext();
    }
//---------------------------------------------------
    cont_.subtext() = "";
    st1 = cont_.text().find("/*"); 
    ed1 = 0; 
    if (st1 != string::npos) {
        if (st1 != 0) {
            cont_.subtext() = cont_.text().substr(ed1, st1 - 1);
        }
        while (st1 != string::npos) {
            ed1 = cont_.text().find("*/", st1); 
            st1 = cont_.text().find("/*", ed1); 
            cont_.subtext() += text().substr(ed1 + 2, st1 - ed1 -2);
        }
        cont_.text() = cont_.subtext();
    }
    return true;
}

int iparams::word(const string& s, vector<string> &num, const string& text) const {
    string::size_type st1 = text.find(s);
    if (st1 == string::npos) {
         if (debug_) cout << "cannot find the name of " << s << endl;
         return 0;
    }
    bool ok = false;
    if (st1 == 0) ok = true;
    if (ok != true) if ((text.at(st1-1) == '.') ||
                        (text.at(st1-1) == ' ') ||
                        (text.at(st1-1) == '	')) 
                          ok = true;
    string::size_type ed1 = st1 + s.length();
    if (ok == true) if ((text.at(ed1) != '=') &&
                        (text.at(ed1) != ' ') &&
                        (text.at(ed1) != '	')) 
                         ok = false;
    while (!ok){
        if (ok != true) if ((text.at(st1-1) == '.') ||
                            (text.at(st1-1) == ' ') ||
                            (text.at(st1-1) == '	')) ok = true;
        ed1 = st1 + s.length();
        if (ok == true) if ((text.at(ed1) != '=') &&
                            (text.at(ed1) != ' ') &&
                            (text.at(ed1) != '	')) ok = false;
        st1 ++;
        st1 = text.find(s, st1);
        if (st1 == string::npos) ok = true;
    }
    if (st1 == string::npos) {
         if (debug_) cout << "cannot find the name of " << s << endl;
         return 0;
    }
    string::size_type st2 = text.find('=', st1);
    if (st2 == string::npos) {
         if (debug_) cout << "input.pin syntacs error at " << s << endl;
         return false;
    }
    st2++;
    string::size_type end = text.find(';', st2);
    if (end == string::npos) {
         if (debug_) cout << "input.pin syntacs error at " << s << endl;
         return 0;
    }
    string nums = text.substr(st2, end-st2);
    int nnums = 0;
    string nums2 = nums;
    while (true) {
        string::size_type ed;
        string::size_type st;
        ++nnums; 

        ed = nums2.length();
        st = nums2.find(',');
        if (st == string::npos) {
            break;
        }
        nums2 = nums2.substr(st + 1, ed - st - 1);
    }
    if (nnums == 1) {
         num.resize(1);
         num[0] = nums;
         return nnums;
    }
    else{
        num.resize(nnums);
        int inum = 0;
        nums2 = nums;
        while (true) {
            string::size_type st;
            string::size_type ed;

            ed = nums2.length();
            st = nums2.find(',');
            if (st == string::npos) {
                break;
            }
            num[inum] = nums2.substr(0,      st);
            nums2        = nums2.substr(st + 1, ed - st);
            ++inum; 
        }
        num[nnums - 1] = nums2;
        return nnums;
    }
}

bool iparams::scope0(const string& s){
    return scope(cont_.text(), s, cont_.subtext());
}

bool iparams::scope(const string& text, const string& s, string& subtext){
    string::size_type st0 = text.find(s); 
    if (st0 == string::npos) return false;
    bool ok = false;
    if (st0 == 0) ok = true;
    if (ok != true) if ((text.at(st0-1) == ' ') ||
                        (text.at(st0-1) == '	')) 
                         ok = true;
    string::size_type ed0 = st0 + s.length();
    if (ok == true) if ((text.at(ed0) != '{') &&
                        (text.at(ed0) != ' ') &&
                        (text.at(ed0) != '	')) 
                         ok = false;
    while (!ok) {
        if (ok != true) if ((text.at(st0-1) == ' ') ||
                            (text.at(st0-1) == '	')) ok = true;
        ed0 = st0 + s.length();
        if (ok == true) if ((text.at(ed0) != '=') &&
                            (text.at(ed0) != ' ') &&
                            (text.at(ed0) != '	')) ok = false;
        st0 ++;
        st0 = text.find(s, st0);
        if (st0 == string::npos) return false;
    }

    string::size_type st1 = text.find('{', st0); 
    if (st1 == string::npos) return false;
    string::size_type str0; 
    string::size_type stl0; 
    string::size_type str1; 
    string::size_type stl1; 
    str0 = st1 + 1;
    stl0 = st1 + 1;
    while(st1 != string::npos){
        str1 = text.find('}', str0); 
        stl1 = text.find('{', stl0); 
	if (stl1 == string::npos) {
             str0 = str0;
	     break;
	}
	if (str1 < stl1) {
             str0 = str0;
	     break;
	}
        str0 = str1 + 1;
        stl0 = stl1 + 1;
    }

    string::size_type ed1 = text.find('}', str0); 
    if (ed1 == string::npos) return false;

    subtext = text.substr(st1 + 1, ed1 - st1);
    if (debug_) cout << "Scope : " << s << endl;
    if (debug_) cout << subtext;
    if (debug_) cout << "Scope : " << s << endl;
    return true;
}

int iparams::sentence(const string& s,    string& sent, 
                      const string& text) const {
    string::size_type st0 = text.find(s); 
    if (st0 == string::npos) return false;
    bool ok = false;
    if (st0 == 0) ok = true;
    if (ok != true) if ((text.at(st0-1) == ' ') ||
                        (text.at(st0-1) == '	')) 
                         ok = true;
    string::size_type ed0 = st0 + s.length();
    if (ok == true) if ((text.at(ed0) != '"') &&
                        (text.at(ed0) != ' ') &&
                        (text.at(ed0) != '	')) 
                         ok = false;
    while (!ok) {
        if (ok != true) if ((text.at(st0-1) == ' ') ||
                            (text.at(st0-1) == '	')) ok = true;
        ed0 = st0 + s.length();
        if (ok == true) if ((text.at(ed0) != '=') &&
                            (text.at(ed0) != ' ') &&
                            (text.at(ed0) != '	')) ok = false;
        st0 ++;
        st0 = text.find(s, st0);
        if (st0 == string::npos) return false;
    }

    string::size_type st1 = text.find('"', st0); 
    if (st1 == string::npos) return false;
    string::size_type ed1 = text.find(';', st0); 
    if (ed1 <  st1)          return false;
                      ed1 = text.find('"', st1 + 1); 
    if (ed1 == string::npos) return false;
    sent = text.substr(st1 + 1, ed1 - st1 - 1);
    if (debug_) cout << "sentence : " << s << endl;
    if (debug_) cout << sent << endl;
    if (debug_) cout << "sentence : " << s << endl;
    return true;
}
