#pragma once
#define STUDY_LIB
#include "../049/study.cpp"
#include "policy.hpp"
const vector<string> arms={"cue","miss","absent","cueEntry","missEntry","absentEntry","cueConfirm","missConfirm","absentConfirm","cueC","missC","absentC"};
string base(string a){return a[0]=='m'?"miss":a[0]=='c'?"cue":"absent";}
struct Probe{
 int clean=1,xy=1,added=1,contrast=1; string masks;
 Probe(Graph s,string a,Case z,ostream* raw=nullptr){
    auto ok=[](B u,B v){return u==8&&v==16;};
    for(B bg:z.noise=="early"&&z.lag?vector<B>{32,64}:vector<B>{0}){
        auto f=[&](B u){
            Graph h=s;
            if(z.lag)step52(h,n,edges(0,bg|u,false),a);
            if(z.lag==2)step52(h,n,edges(bg|u,0,false),a);
            return h.infer(law)[0]&S;
        };
        B u=f(2),v=f(4),b=f(0);
        if(!masks.empty())masks+='/';
        masks+=to_string(b>>3)+":"+to_string(u>>3)+":"+to_string(v>>3);
        int x=ok(u,v),y=ok(u&24,v&24),ad=ok(u&~b,v&~b),ct=ok(u&~v,v&~u);
        clean&=x;xy&=y;added&=ad;contrast&=ct;
        if(raw)*raw<<a<<','<<z.id()<<','<<bg<<','<<x<<','<<y<<','<<ad<<','<<ct<<'\n';
    }
 }
};
int size51(const R&r){int x=0;for(auto b:r)x+=countB(b);return x;}
int dist(R r,const R&y){for(int j=0;j<n;j++)r[j]^=y[j];return size51(r);}
void wait51(Graph&s,string a,int t=128){
 for(int j=0;j<t;j++)step52(s,n,{},a);
}
