#include<bits/stdc++.h>
using namespace std;
int a1[1005][1005],a2[1005][1005],ans1[1005],ans2[1005];
int n;string s;
bool sta[1005];
void lineswap(int p){
	for(int j=0;j<2*n;j++){
		a1[n][j]=a1[p][j];a2[n][j]=a2[p][j];
	}
	for(int i=p+1;i<=n;i++)
		for(int j=0;j<2*n;j++){
			a1[i-1][j]=a1[i][j];a2[i-1][j]=a2[i][j];
		}
}
void printline(){
	for(int i=0;i<n;i++){
		for(int j=0;j<2*n;j++){
			string ans=to_string(a1[i][j]);
			if(a2[i][j]!=1)ans=ans+"/"+to_string(a2[i][j]);
			cout<<setw(10)<<ans;
		}
		cout<<endl;
	}
	cout<<endl;
}
void lineprint(){
	for(int i=0;i<n;i++){
		for(int j=n;j<2*n;j++){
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
	cout<<"请输入矩阵维数n:"<<endl;
	cin>>n;//n:the size
	cout<<"请输入矩阵:"<<endl;
	for(int i=0;i<n;i++)
		for(int j=0;j<n;j++)
			sread(s,i,j);
	for(int i=0;i<n;i++)
		for(int j=n;j<2*n;j++){
			a2[i][j]=1;
			if(j==i+n)a1[i][j]=1;
		}
	int pos=0,cnt=0;
	while(pos<n){
		int u1=a1[pos][pos],u2=a2[pos][pos];
		if(u1==0){
			do{
				lineswap(pos);cnt++;
			}while(a1[pos][pos]==0&&cnt!=n-pos);
			if(cnt==n-pos)pos++;
			cnt=0;
		}
		else{
			for(int j=pos;j<2*n;j++){
				a1[pos][j]*=u2;a2[pos][j]*=u1;
				int tmp=abs(__gcd(a1[pos][j],a2[pos][j]));
				a1[pos][j]/=tmp;a2[pos][j]/=tmp;
				if(a2[pos][j]<0){a1[pos][j]*=-1;a2[pos][j]*=-1;}
			}
			for(int i=0;i<n;i++){
				if(i==pos)continue;
				int v1=a1[i][pos],v2=a2[i][pos];
				for(int j=pos;j<2*n;j++){
					if(v1==0)continue;
					a1[pos][j]*=v1;a2[pos][j]*=v2;
					a1[pos][j]*=-1;
					add(i,j,pos,j);
					a1[pos][j]/=-v1;a2[pos][j]/=v2;
				}
			}
			pos++;
		}
		printline();
	}
	cout<<"逆矩阵为:"<<endl;
	lineprint();
	return 0;
}
/*
4
3 3 -4 -3
0 6 1 1
5 4 2 1
2 3 3 2

5
2 1 0 0 0
0 2 1 0 0
0 0 2 1 0
0 0 0 2 1
0 0 0 0 2
*/