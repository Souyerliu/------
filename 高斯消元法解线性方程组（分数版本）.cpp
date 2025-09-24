#include<bits/stdc++.h>
using namespace std;
int a1[1005][1005],a2[1005][1005],ans1[1005],ans2[1005];
int n,m;string s;
bool sta[1005];
void lineswap(int p){
	for(int j=0;j<m;j++){
		a1[n][j]=a1[p][j];a2[n][j]=a2[p][j];
	}
	for(int i=p+1;i<=n;i++)
		for(int j=0;j<m;j++){
			a1[i-1][j]=a1[i][j];a2[i-1][j]=a2[i][j];
		}
}
void lineprint(){
	for(int i=0;i<n;i++){
		for(int j=0;j<m;j++){
			cout<<a1[i][j]<<'/'<<a2[i][j]<<' ';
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
	cout<<"请输入增广矩阵维数(n行m列):"<<endl;
	cin>>n>>m;//n:how many equations m-1:how many variaties
	cout<<"请输入增广矩阵(分数请以a/b形式输入):"<<endl;
	for(int i=0;i<n;i++)
		for(int j=0;j<m;j++)
			sread(s,i,j);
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
			for(int j=pos;j<m;j++){
				a1[pos][j]*=u2;a2[pos][j]*=u1;
				int tmp=abs(__gcd(a1[pos][j],a2[pos][j]));
				a1[pos][j]/=tmp;a2[pos][j]/=tmp;
				if(a2[pos][j]<0){a1[pos][j]*=-1;a2[pos][j]*=-1;}
			}
			for(int i=0;i<n;i++){
				if(i==pos)continue;
				int v1=a1[i][pos],v2=a2[i][pos];
				for(int j=pos;j<m;j++){
					if(v1==0)continue;
					a1[pos][j]*=v1;a2[pos][j]*=v2;
					a1[pos][j]*=-1;
					add(i,j,pos,j);
					a1[pos][j]/=-v1;a2[pos][j]/=v2;
				}
			}
			pos++;
		}
		//lineprint();
	}
	lineprint();
	cout<<"方程组求解结果:"<<endl;
	for(int i=0;i<n;i++){
		a2[i][m]=1;
		for(int j=0;j<m-1;j++)add(i,m,i,j);
		for(int j=0;j<m-1;j++){
			if(a1[i][m]==a1[i][j]&&a2[i][m]==a2[i][j]&&a1[i][m]!=0){
				ans1[j+1]=a1[i][m-1]*a2[i][j];ans2[j+1]=a2[i][m-1]*a1[i][j];
				int tmp=abs(__gcd(ans1[j+1],ans2[j+1]));
				ans1[j+1]/=tmp;ans2[j+1]/=tmp;
				sta[j+1]=1;
			}
			else if(a1[i][m]==0&&a1[i][m-1]!=0){
				cout<<"No answer"<<endl;return 0;
			}
		}
	}
	for(int i=0;i<max(m-1,n);i++){
		if(i>=m-1)continue;
		cout<<"x_"<<i+1<<'=';
		if(sta[i+1]){
			if(a2[i][m-1]==1||a1[i][m-1]==0)cout<<a1[i][m-1]<<endl;
			else cout<<a1[i][m-1]<<'/'<<a2[i][m-1]<<endl;
		}
		else{
			if(a1[i][m-1]!=0)cout<<a1[i][m-1]<<'/'<<a2[i][m-1];
			bool flag=0;
			for(int j=i+1;j<m-1;j++){
				if(a1[i][j]!=0){
					if(a1[i][j]<0&&flag)cout<<'+';
					if(!flag)flag=1;
					cout<<-a1[i][j]<<'/'<<a2[i][j]<<"*x_"<<j+1;sta[i+1]=1;
				}
			}flag=0;
			if(!sta[i+1])cout<<"any value";
			cout<<endl;
		}	
	}
	/*int tnc=0;
	for(int i=0;i<n;i++){
		bool f=1;
		for(int j=0;j<m;j++)
			if(a1[i][j]!=0)f=0;
		if(f)tnc++;
		f=1;
	}
	cout<<"The rank is:"<<n-tnc<<endl;*/
	return 0;
}
/*
5 6
1 3 5 -4 0 1 
1 3 2 -2 1 -1
1 -2 1 -1 -1 3 
1 -4 1 1 -1 3
1 2 1 -1 1 -1

4 5
3 4 -5 7 0
2 -3 3 -2 0
4 11 -13 16 0
7 -2 1 3 0

5 5
1 2 3 -1 1
3 2 1 -1 1
2 3 1 1 1
2 2 2 -1 1
5 5 2 0 2

4 5
1 2 -1 1 0
2 0 2 0 0
0 -4 5 -2 0
3 -2 6 -1 0

5 6
1 3 5 -4 0 0
1 3 2 -2 1 0
1 -2 1 -1 -1 0
1 -4 1 1 -1 0
1 2 1 -1 1 0
*/