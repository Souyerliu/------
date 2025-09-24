#include<iostream>
using namespace std;
double a[1005][1005],ans[1005];int n,m;
bool sta[1005];
void lineswap(int p){
	for(int j=0;j<m;j++)a[n][j]=a[p][j];
	for(int i=p+1;i<=n;i++)
		for(int j=0;j<m;j++)a[i-1][j]=a[i][j];
}
void lineprint(){
	for(int i=0;i<n;i++){
		for(int j=0;j<m;j++){
			if(abs(a[i][j])<1e-10)a[i][j]=0;
			cout<<a[i][j]<<' ';
		}
		cout<<endl;
	}
	cout<<endl;
}
int main(){
	cout<<"请输入增广矩阵维数(n行m列):"<<endl;
	cin>>n>>m;//n:how many equations m-1:how many variaties
	cout<<"请输入增广矩阵:"<<endl;
	for(int i=0;i<n;i++)
		for(int j=0;j<m;j++)
			cin>>a[i][j];
	int pos=0,cnt=0;
	while(pos<n){
		double u=a[pos][pos];
		if(u==0){
			do {
				lineswap(pos);cnt++;
			}while(a[pos][pos]==0&&cnt!=n-pos);
			if(cnt==n-pos)pos++;
			cnt=0;
		}
		else{
			for(int j=0;j<m;j++)a[pos][j]/=u;
			for(int i=0;i<n;i++){
				if(i==pos)continue;
				double v=a[i][pos];
				for(int j=0;j<m;j++){
					a[i][j]-=a[pos][j]*v;
				}
			}
			pos++;
		}
		//lineprint();
	}
	/*for(int i=0;i<n;i++){
		bool f=1;
		for(int j=0;j<m;j++)
			if(a[i][j]!=0)f=0;
		if(f)lineswap(i);
		f=1;
	}*/
	lineprint();
	cout<<"方程组求解结果:"<<endl;
	for(int i=0;i<n;i++){
		for(int j=0;j<m-1;j++)a[i][m]+=a[i][j];
		for(int j=0;j<m-1;j++){
			if(a[i][m]==a[i][j]&&a[i][m]!=0){
				ans[j+1]=a[i][m-1]/a[i][j];
				sta[j+1]=1;
			}
			else if(a[i][m]==0&&a[i][m-1]!=0){
				cout<<"No answer"<<endl;return 0;
			}
		}
	}
	for(int i=0;i<max(m-1,n);i++){
		if(i>=m-1)continue;
		cout<<"x_"<<i+1<<'=';
		if(sta[i+1])cout<<a[i][m-1]<<endl;
		else{
			if(a[i][m-1]!=0)cout<<a[i][m-1];
			bool flag=0;
			for(int j=i+1;j<m-1;j++){
				if(a[i][j]!=0){
					if(a[i][j]<0&&flag)cout<<'+';
					if(!flag)flag=1;
					cout<<-a[i][j]<<"x_"<<j+1;sta[i+1]=1;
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
			if(a[i][j]!=0)f=0;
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
*/