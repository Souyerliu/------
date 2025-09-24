#include<bits/stdc++.h>
using namespace std;
int a1[1005][1005],a2[1005][1005],ans1[1005],ans2[1005];
int n;string s;
bool sta[1005];
void printline(){
	for(int i=0;i<2*n;i++){
		for(int j=0;j<n;j++){
			string ans=to_string(a1[i][j]);
			if(a2[i][j]!=1)ans=ans+"/"+to_string(a2[i][j]);
			cout<<setw(10)<<ans;
		}
		cout<<endl;
	}
	cout<<endl;
}
void lineprint(int s,int t){//print from line s to line t
	for(int i=s;i<t;i++){
		for(int j=0;j<n;j++){
			string ans=to_string(a1[i][j]);
			if(a2[i][j]!=1)ans=ans+"/"+to_string(a2[i][j]);
			cout<<setw(10)<<ans;
		}
		cout<<endl;
	}
	cout<<endl;
}
void sread(string s,int i,int j){
	cin>>s;int sgn=1;
	if(s[0]=='-')sgn=-1;
	int st=sgn==1?0:1;
	if(s.find("/")!=string::npos){
		for(int p=st;p<s.find("/");p++)
			a1[i][j]=a1[i][j]*10+s[p]-'0';
		for(int p=s.find("/")+1;p<s.size();p++)
			a2[i][j]=a2[i][j]*10+s[p]-'0';
	}
	else{
		for(int p=st;p<s.size();p++)
			a1[i][j]=a1[i][j]*10+s[p]-'0';
		a2[i][j]=1;
	}
	a1[i][j]*=sgn;
}
void add(int i1,int j1,int i2,int j2){
	if(a1[i2][j2]==0)return;
	int lcm=a2[i1][j1]*a2[i2][j2]/__gcd(a2[i1][j1],a2[i2][j2]);
	a1[i1][j1]=a1[i1][j1]*lcm/a2[i1][j1]+a1[i2][j2]*lcm/a2[i2][j2];
	a2[i1][j1]=lcm/abs(__gcd(a1[i1][j1],lcm));	
	a1[i1][j1]/=abs(__gcd(a1[i1][j1],lcm));
}
int main(){
	cout<<"请输入二次型矩阵维数n:"<<endl;
	cin>>n;//n:the size
	cout<<"请输入二次型矩阵:"<<endl;
	for(int i=0;i<n;i++)
		for(int j=0;j<n;j++)
			sread(s,i,j);
	for(int i=n;i<2*n;i++)
		for(int j=0;j<n;j++){
			a2[i][j]=1;
			if(i==j+n)a1[i][j]=1;
		}
	int pos=0,cnt=0;
	while(pos<n){
		int u1=a1[pos][pos],u2=a2[pos][pos];
		if(u1==0){
			int cur=0;
			while(a1[pos][cur]==0)cur++;
			for(int i=0;i<2*n;i++)
				add(i,pos,i,cur);
			for(int j=0;j<n;j++)
				add(pos,j,cur,j);
		}
		else{
			for(int j=0;j<pos;j++){
				if(a1[pos][j]!=0){
					int v1=a1[pos][j]*a2[j][j],v2=a2[pos][j]*a1[j][j];
					for(int k=0;k<2*n;k++){
						if(v1==0)continue;
						a1[k][j]*=v1;a2[k][j]*=v2;
						a1[k][j]*=-1;
						add(k,pos,k,j);
						a1[k][j]/=-v1;a2[k][j]/=v2;
					}
					for(int k=0;k<n;k++){
						if(v1==0)continue;
						a1[j][k]*=v1;a2[j][k]*=v2;
						a1[j][k]*=-1;
						add(pos,k,j,k);
						a1[j][k]/=-v1;a2[j][k]/=v2;
					}
					printline();
				}
			}
			pos++;
		}
		printline();
	}int flag=0;
	cout<<"The canonical form is:"<<endl;
	cout<<"f=";
	for(int i=0;i<n;i++){
		if(a1[i][i]){
			if(a1[i][i]>0&&flag)cout<<'+';
			if(a1[i][i]>0)flag=1;
			if(a2[i][i]!=1)cout<<a1[i][i]<<'/'<<a2[i][i]<<"y"<<i+1<<"^2";
			else if(a1[i][i]==1)cout<<"y"<<i+1<<"^2";
			else if(a1[i][i]==-1)cout<<"-y"<<i+1<<"^2";
			else cout<<a1[i][i]<<"y"<<i+1<<"^2";
		}
	}
	cout<<endl;
	lineprint(0,n);
	cout<<"矩阵标准形为:"<<endl;
	lineprint(n,2*n);
	return 0;
}
/*
4
1 1 0 0
1 0 0 0
0 0 0 1
0 0 1 0
*/