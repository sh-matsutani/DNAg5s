#ifndef combinatory_included
#define combinatory_included

class combinatory {
    int iseed;
 public:
    combinatory();
    ~combinatory() {}
    void operator()(vector<int>& result, const vector<int>& candidate,
                     const int&  ngene) const;
    void comb(vector<int>& result, const vector<int>& candidate,
              vector<int>& chosen, vector<int>&       unchosen,
                const int& igene) const;
    vector<int> pickup_crush(const vector<int>& original, 
                             const int&         ichoise) const;
    void attach(vector<int>& attached, const vector<int>& newone) const;
};


#endif
