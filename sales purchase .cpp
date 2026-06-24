#include<iostream>
#include<conio.h>
#include<fstream>
#include<string.h>
using namespace std;
struct product
{
	int pid;
	char pname[30];
	int balance;
};
struct purchase
{
	int prid;
	int pid;
	int qty;
	int ppu;
};
struct sales
{
	int salid;
	int pid;
	int qty;
	int ppu;
};
void productmenu();
void purchasemenu();
void salesmenu();
int main()
{
	char ch;
	while (1)
	{
		cout<<"1.Product "<<endl;
		cout<<"2.purchase "<<endl;
		cout<<"3.sales "<<endl;
		cout<<"4.exit "<<endl;
		ch=getche();
		cout<<endl;
		if(ch=='1')
		{
			productmenu();
		}
		else if(ch=='2')
		{
			purchasemenu();
		}
		else if(ch=='3')
		{
			salesmenu();
		}
		else if(ch=='4')
		{
			break;
		}
		else
		{
			cout<<"Invalid selection "<<endl;
		}
	}
}
void add();
void display();
void modify();
void delet();
void productmenu()
{
	char ch;
	while(1)
	{
		cout<<"1.add product "<<endl;
		cout<<"2.display product "<<endl;
		cout<<"3.modify product "<<endl;
		cout<<"4.delete product "<<endl;
		ch=getche();
		cout<<endl;
		if(ch=='1')
		{
			add();
		}
		else if(ch=='2')
		{
			display();
		}
		else if(ch=='3')
		{
			modify();
		}
		else if(ch=='4')
		{
			delet();
		}
		else
		{
			cout<<"Invalid selection "<<endl;
		}
		
	}
}
void add()
{
	product p;
	ofstream ofp("product.bin", ios_base::app);
	cout<<"enter product id, name respectively "<<endl;
	cin>>p.pid;
	cin>>p.pname;
	p.balance=0;
	ofp.write(reinterpret_cast<char*>(&p),sizeof(p));
	ofp.close();
	cout<<"data successfully written "<<endl;
	getch();
	
}
void display()
{
	product p;
	ifstream ifp("product.bin");
	cout<<"Pid\tPname\tBalance"<<endl;
	while(ifp.read(reinterpret_cast<char*>(&p),sizeof(p)))
	{
	   cout<<p.pid<<"\t"<<p.pname<<"\t"<<p.balance<<endl;	
	}
	getch();
	ifp.close();
}
void modify()
{
	product p;
	int n;
	cout<<"enter pid of the product whose data u want to modify :"<<endl;
	cin>>n;
	ifstream ifp("product.bin");
	ofstream ofp("temp.bin");
	while(ifp.read(reinterpret_cast<char*>(&p),sizeof(p)))
	{
		if(p.pid==n)
		{
		cout<<"enter new product name "<<endl;
		cin>>p.pname;
    	}
		ofp.write(reinterpret_cast<char*>(&p),sizeof(p));
	}
	ifp.close();
	ofp.close();
	ifstream ifp2("temp.bin");
	ofstream ofp2("product.bin");
	while(ifp2.read(reinterpret_cast<char*>(&p),sizeof(p)))
	{
		ofp2.write(reinterpret_cast<char*>(&p),sizeof(p));
	}
	ifp2.close();
	ofp2.close();
	cout<<"data successfully modified"<<endl;
	getch();
}
void delet()
{
	product p;
	int n;
	cout<<"enter the pid of the product whose data u want to delete "<<endl;
	cin>>n;
	ifstream ifp("product.bin");
	ofstream ofp("temp.bin");
	while(ifp.read(reinterpret_cast<char*>(&p),sizeof(p)))
	{
		if(p.pid!=n)
		{
			ofp.write(reinterpret_cast<char*>(&p),sizeof(p));
		}
	}
	ifp.close();
	ofp.close();
	ifstream ifp2("temp.bin");
	ofstream ofp2("product.bin");
	while(ifp2.read(reinterpret_cast<char*>(&p),sizeof(p)))
	{
		ofp2.write(reinterpret_cast<char*>(&p),sizeof(p));
	}
	cout<<"data deleted successfully "<<endl;
	ifp2.close();
	ofp2.close();
	getch();
	
}
void purchasemenu()
{
	int pid,qty,ppu;
  purchase pr;
  cout<<"enter purchase id : "<<endl;
  cin>>pr.prid;
  cout<<"enter product id : "<<endl;
  cin>>pid;
  cout<<"enter qty : "<<endl;
  cin>>qty;
  cout<<"enter price pr unit :"<<endl;
  cin>>ppu;
  pr.pid=pid;
  pr.qty=qty;
  pr.ppu=ppu;
  ofstream ofpr("purchase.bin",ios_base::app);
  ofpr.write(reinterpret_cast<char*>(&pr),sizeof(pr));
  ofpr.close();
  product p;
  int found=0;
  ifstream ifp("product.bin");
  ofstream ofp("temp.bin");
  while(ifp.read(reinterpret_cast<char*>(&p),sizeof(p)))
  {
  	if(p.pid==pid)
  	{
  		found=1;
  		p.balance+=qty;
	  }
	  ofp.write(reinterpret_cast<char*>(&p),sizeof(p));
  }  
  ifp.close();
  ofp.close();
  if (found==0)
  {
  	cout<<"[product with this qty does not exist "<<endl;
  	getch();
  	return;
  }
  ifstream ifp2("temp.bin");
  ofstream ofp2("product.bin");
  while(ifp2.read(reinterpret_cast<char*>(&p),sizeof(p)))
  {
  	ofp2.write(reinterpret_cast<char*>(&p),sizeof(p));
  }
  ifp2.close();
  ofp2.close();
  cout<<"purchase data save + balance updated "<<endl;
  getch();
  
  	
  	
}
void salesmenu()
{
	int pid,qty,ppu;
  sales sl;
  cout<<"enter sales id : "<<endl;
  cin>>sl.salid;
  cout<<"enter product id : "<<endl;
  cin>>pid;
  cout<<"enter qty : "<<endl;
  cin>>qty;
  cout<<"enter price pr unit :"<<endl;
  cin>>ppu;
  sl.pid=pid;
  sl.qty=qty;
  sl.ppu=ppu;
  ofstream ofsl("sales.bin",ios_base::app);
  ofsl.write(reinterpret_cast<char*>(&sl),sizeof(sl));
  ofsl.close();
  product p;
  int found=0;
  ifstream ifp("product.bin");
  ofstream ofp("temp.bin");
  while(ifp.read(reinterpret_cast<char*>(&p),sizeof(p)))
  {
  	if(p.pid==pid)
  	{
  		found=1;
  		if(p.balance>=qty)
  		p.balance-=qty;
  		else
  		cout<<"insufficient balancce "<<endl;
	  }
	  ofp.write(reinterpret_cast<char*>(&p),sizeof(p));
  }  
  ifp.close();
  ofp.close();
  if (found==0)
  {
  	cout<<"[product with this qty does not exist "<<endl;
  	getch();
  	return;
  }
  ifstream ifp2("temp.bin");
  ofstream ofp2("product.bin");
  while(ifp2.read(reinterpret_cast<char*>(&p),sizeof(p)))
  {
  	ofp2.write(reinterpret_cast<char*>(&p),sizeof(p));
  }
  ifp2.close();
  ofp2.close();
  cout<<"purchase data save + balance updated "<<endl;
  getch();
  
  	
  	
}