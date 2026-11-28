#include<iostream>
#include<string>
#include<fstream>
#include<cmath>
using namespace std;

class TLB
{
public:
	int counter;
	int VPN;
	int PPN;

	TLB()
	{
		counter = -1;
		VPN = -1;
		PPN = -1;
	}
};

int main(int argc, char* argv[])
{
	string PageTableFile = argv[1];
	string TLBAccesses = argv[2];
	string Replacement_policy = argv[3];
	string ways = argv[4];
	string output = "22115031_" + PageTableFile+ "_" + TLBAccesses+ "_" + Replacement_policy +"_" + ways + ".txt";
	PageTableFile = PageTableFile + ".txt";
	TLBAccesses = TLBAccesses + ".txt";
	
	int Associativity = 0;
	int len = ways.length();
	for (int i = len - 1; i >= 0; i--)
	{
		int y = (int)ways[i] - 48;
		Associativity += y * pow(10, len - 1 - i);
	}

	int implementation = 0;
	if (Replacement_policy == "LRU")
	{
		implementation = Associativity - 1;
	}
	
	int VirtualAdd[10000];int pagesize;int misses = 0;
	ifstream readva;
	readva.open(TLBAccesses);
	readva >> pagesize; pagesize = pow(2, pagesize);
	
	int Accesses = 0;
	while (!readva.eof())
	{
		readva >> VirtualAdd[Accesses];
		Accesses++;
	}
	readva.close();
	
	int PageTable[20000];

	ifstream readpt;
	readpt.open(PageTableFile);
	string check; int ch = 0;
	int PageTableEntries = 0;
	while (readpt.eof() == 0)
	{
		if (ch == 0) {
			getline(readpt, check);
			if (check == "VPN      PFN") ch = 1;
		}
		if (ch) {
			readpt >> PageTable[PageTableEntries];
			PageTableEntries++;
		}

	}
	readpt.close();
	
	TLB arr[4096];
	ofstream write;
	write.open(output);

	for (int i = 0; i < Accesses-1; i++)
	{
		int PA; int miss = 0, VPN,  PPN, pageoffset;
		VPN = VirtualAdd[i] / pagesize;
		pageoffset = VirtualAdd[i] % pagesize;

		int j = 0;
		while ((VPN != arr[j].VPN) && (j < Associativity) && (miss == 0))
		{
			if ((arr[j].VPN == -1) || (j == Associativity - 1)) { miss = 1; }
			else { j++; }
		}

		if (miss == 0)
		{
			if (arr[j].counter != 0)
			{
				int x = arr[j].counter;
				arr[j].counter = 0;

				for (int z = 0; z < Associativity; z++)
				{
					if ((arr[z].counter < x) && (arr[z].counter >= 0) && (z != j))
						arr[z].counter++;
				}
			}
			PPN = arr[j].PPN;
			PA = (PPN * pagesize) + pageoffset;
			write << PA << " HIT\n";
		}
		else
		{
			misses++; int k = 0;
			while ((PageTable[k] != VPN)&&(k<PageTableEntries)) 
			{ k += 2; }
			PPN = PageTable[k + 1];

			if ((j != (Associativity - 1)) || (arr[j].VPN == -1))
			{
				arr[j].VPN = VPN; arr[j].PPN = PPN; arr[j].counter = 0;
				for (int z = 0; z < j; z++) { arr[z].counter++; }
				PA = (PPN * pagesize) + pageoffset;
				write << PA << " MISS\n";
			}

			else if ((j == Associativity - 1) && (arr[j].counter != -1))
			{
				for (int z = 0; z < Associativity; z++)
				{
					
					if (arr[z].counter == implementation)
					{
						j = z;
						arr[z].counter = 0;
						arr[z].VPN = VPN;
						arr[z].PPN = PPN;
					}
				}
				for (int z = 0; z < Associativity; z++)
				{
					if (z != j)
						arr[z].counter++;
				}
				PA = (PPN * pagesize) + pageoffset;
				write << PA << " MISS\n";
			}
		}
	}
	write.close();

	ifstream inFile(output);

	string existingData;
	string line;
	while (!inFile.eof())
	{
		getline(inFile, line);
			existingData += line + '\n';
	}
	inFile.close();

	ofstream outFile(output);

	outFile << "TOTAL_ACCESSES = " << Accesses - 1 << endl;
	outFile << "TOTAL_MISSES = " << misses << endl;
	outFile << "TOTAL_HITS = " << Accesses - misses - 1 << endl;

	outFile << existingData;

	outFile.close();
	return 0;
}
