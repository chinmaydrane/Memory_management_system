//OS COURSE PROJECT PHASE 1

#include<algorithm>
#include<fstream>
#include<iostream>
#include<string>

using namespace std;

class VM
{
	private:
    char buffer[40];
    char Memory[100][4];
    char IR[4];
    char R[4];
    bool C;
    int IC;
    int SI;
    fstream infile;
    ofstream outfile;

    void init() 
	{
        fill(buffer, buffer + sizeof(buffer), '_');
        fill(&Memory[0][0], &Memory[0][0] + sizeof(Memory), '_');
        fill(IR, IR + sizeof(IR), '_');
        fill(R, R + sizeof(R), '_');
        IC = 0;
        C = true;
        SI = 0;
    }

    void resetBuffer() 
	{
        fill(buffer, buffer + sizeof(buffer), '_');
    }

    void MOS() 
	{
        switch(SI) 
		{
        case 1:
            READ();
            break;
        case 2:
            WRITE();
            break;
        case 3:
            TERMINATE();
            break;
        }
        SI = 0;
    }

    void LOAD() 
	{
        if(infile.is_open()) 
		{
            string s;
            while(getline(infile, s)) 
			{
                if(s[0] == '$' && s[1] == 'A' && s[2] == 'M' && s[3] == 'J') 
				{
                    init();
                    cout << "New Job started\n";
                }
                else if(s[0] == '$' && s[1] == 'D' && s[2] == 'T' && s[3] == 'A') 
				{
                    cout << "Data card loading\n";
                    resetBuffer();
                    STARTEXE();
                }
                else if(s[0] == '$' && s[1] == 'E' && s[2] == 'N' && s[3] == 'D') 
				{
                    cout << "END of Job\n";
                }
                else 
				{
                    cout << "Program Card loading\n";
                    int length = s.size();
                    resetBuffer();
                    for(int i = 0; i < length; i++) 
					{
                        buffer[i] = s[i];
                    }

                    int buff = 0;
                    while(buff < 40 && buffer[buff] != '_') 
					{
                        for(int j = 0; j < 4; j++) 
						{
                            if(buffer[buff] == 'H') 
							{
                                Memory[IC][j] = 'H';
                                buff++;
                                break;
                            }
                            Memory[IC][j] = buffer[buff]; //Load each instruction to memory sequentially
                            buff++;
                        }
                        IC++;
                    }
                }

                for(int i = 0; i < 100; i++) 
				{
                    cout << "M[" << i << "]\t";
                    for(int j = 0; j < 4; j++) 
					{
                        cout << Memory[i][j];
                    }
                    cout << endl;
                }
            }
            infile.close();
        }
    }

    void STARTEXE() 
	{
        IC = 0;
        EXECUTEUSERPROGRAM();
    }

    void READ() 
	{
        cout << "Read function called\n";
        string data;
        getline(infile, data);
        int len = data.size();
        for(int i = 0; i < len; i++) 
		{
            buffer[i] = data[i];
        }
        int buff = 0, mem_ptr = (IR[2] - '0') * 10;
        while(buff < 40 && buffer[buff] != '_') 
		{
            for(int i = 0; i < 4; i++) 
			{
                Memory[mem_ptr][i] = buffer[buff];
                buff++;
            }
            mem_ptr++;
        }
        resetBuffer();
    }

    void WRITE() 
	{
        cout << "Write function called\n";
        if(!outfile) 
		{
            cerr << "Error opening output file!" << endl;
            return;
        }
        for(int i = (IR[2] - '0') * 10; i < (IR[2] - '0' + 1) * 10; i++) 
		{
            for(int j = 0; j < 4; j++) 
			{
                if(Memory[i][j] != '_') 
				{
                    outfile << Memory[i][j];
                }
            }
        }
        outfile << "\n";
        outfile.flush();
    }

    void TERMINATE() 
	{
        if(!outfile) 
		{
            cerr << "Error opening output file!" << endl;
            return;
        }
        cout << "Terminate called\n\n";
        outfile << "-----------------------------------------------------------------------------------" << endl;
        outfile << "-----------------------------------------------------------------------------------" << endl;
    }

    void EXECUTEUSERPROGRAM() 
	{
        while(IC < 99 && Memory[IC][0] != '_') 
		{
            for(int i = 0; i < 4; i++) 
			{
                IR[i] = Memory[IC][i];
            }
            IC++;

            if(IR[0] == 'G' && IR[1] == 'D') 
			{
                SI = 1;
                MOS();
            }
            else if(IR[0] == 'P' && IR[1] == 'D') 
			{
                SI = 2;
                MOS();
            }
            else if(IR[0] == 'H') 
			{
                SI = 3;
                MOS();
                return;
            }
            else if(IR[0] == 'L' && IR[1] == 'R') 
			{
                for(int i = 0; i < 4; i++) 
				{
                    R[i] = Memory[(IR[2] - '0') * 10 + (IR[3] - '0')][i];
                }
            }
            else if(IR[0] == 'S' && IR[1] == 'R') 
			{
                for(int i = 0; i < 4; i++) 
				{
                    Memory[(IR[2] - '0') * 10 + (IR[3] - '0')][i] = R[i];
                }
            }
            else if(IR[0] == 'C' && IR[1] == 'R') 
			{
                int cnt = 0;
                for(int i = 0; i < 4; i++) 
				{
                    if (Memory[(IR[2] - '0') * 10 + (IR[3] - '0')][i] == R[i]) 
					{
                        cnt++;
                    }
                }
                C = (cnt == 4);
            }
            else if(IR[0] == 'B' && IR[1] == 'T') 
			{
                if(C) 
				{
                    IC = (IR[2] - '0') * 10 + (IR[3] - '0');
                }
            }
        }
    }

	public:
    VM() 
	{
        infile.open("input1.txt", ios::in);
        outfile.open("output1.txt", ios::app);
        if(!outfile) 
		{
            cerr << "Error opening output file!" << endl;
            return;
        }
        init();
        LOAD();
        outfile.close();
    }
};

int main() 
{
    VM v;
    return 0;
}

