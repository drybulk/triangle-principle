// Observer only: exact within-row risk sets.
struct Stratum {
    int in=0,out=0,hi=0,ho=0;
    void add(bool selected,bool hit){
        if(selected){in++;hi+=hit;}else{out++;ho+=hit;}
    }
};
struct Total{
    double A=0,B=0;
    int n=0;
    void add(const Stratum&s){
        if(!s.in||!s.out)return;
        int b=min(s.in,s.out);
        n+=b;A+=double(s.hi)*b/s.in;B+=double(s.ho)*b/s.out;
    }
};
