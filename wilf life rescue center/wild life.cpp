#include<iostream>
#include<fstream>
using namespace std;

void menu();
int getChoice(int , int);
int numValid(int , int);
void charValid(char* , int);
void registerAnimal();
void generateID(char* , int , ifstream&);
void validType(char* , int);
void toLower(char*);
void updateTreatment();
bool same(char* , char* , int);
void skip(int , ifstream&);
void copyarr(char* , char* , int);
void scheduleRelease();
void report();
void checkHabitat(char* , int, char*);


int main()
{
	
	int choice = 0;
	
	do
	{
		menu();
		choice = getChoice(1 , 5);
		cin.ignore();
		
		switch(choice)
		{
			case 1:
				registerAnimal();
				break;
			
			case 2:
				updateTreatment();
				break;
			
			case 3:
				scheduleRelease();
				break;
			
			case 4:
				report();
				break;
			
			default:
				cout<<"Program Terminated" <<endl;
		}
		
	}while(choice!=5);
	
	system("pause");
	return 0;
}

void menu()
{	
	cout<<"Menu___________________" <<endl <<endl;
	cout<<"1) Register Animal" <<endl
		<<"2) Daily Treatment Update" <<endl
		<<"3) Schedule Release" <<endl
		<<"4) Report" <<endl
		<<"5) Exit" <<endl <<endl;
}

int getChoice(int start , int end)
{
	cout<<"Enter your choice: ";
	int choice = numValid(end , start);

	return choice;
}

int numValid(int greater, int less)
{
	int num = 0;
	while(! (cin >> num && num>=less && num<=greater) )
	{
		cout<<"invalid input!" <<endl
			<<"Enter again: ";
		cin.clear();
		cin.ignore();
	}

	return num;
}

void charValid(char* array , int size)
{
	while(true)
	{
		cin.getline(array , size);
		bool allLetters = true;
        for (int i = 0; *(array+i) != '\0' ; ++i)
		{
            char c = *(array+i);
            if (! ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ') )
			{
                allLetters = false;
                break;
            }
        }

        if (!allLetters)
		{
            cout << "Invalid character detected. Use letters only" <<endl
			<<"Enter again: ";
            continue;
        }

        break;
	}
}

void registerAnimal()
{
	const int ID_size = 12;
	const int type_size = 10;
	const int date_size = 3;
	const int location_size = 20;
	const int description_size = 30;
	const int name_size = 20;
	const int current_year = 2025;
	
	char animalID[ID_size];
	char animalType[type_size];
	int rescueDate[date_size];
	char location[location_size];
	char injuryDescription[description_size];
	int healthScore = 0;
	char vetName[name_size];
	
	cout<<endl <<"Register Animal___________________" <<endl <<endl;
	
	ifstream animalsDetails("rescue_animal.txt");
	generateID(animalID , ID_size , animalsDetails);
	animalsDetails.close();
	cout<<"Animal ID generated: " <<animalID <<endl;
	
	cout<<"Enter Animal Type: ";
	validType(animalType , type_size);
	cout<<"Enter Rescue Date (DDMMYYYY): ";
	rescueDate[0] = numValid(30 , 0);
	rescueDate[1] = numValid(12 , 0);
	rescueDate[2] = numValid(current_year , current_year);
	cin.ignore();
	cout<<"Enter Location: ";
	charValid(location , location_size);
	cout<<"Enter Description: ";
	charValid(injuryDescription , description_size);
	cout<<"Enter Health score: ";
	healthScore = numValid(100 , 0);
	cin.ignore();
	cout<<"Enter Vet Name: ";
	charValid(vetName , name_size);
	
	fstream saveData("rescue_animal.txt" , ios::app);
	saveData<<animalID <<endl
		<<animalType <<endl
		<<rescueDate[0] <<"/" <<rescueDate[1] <<"/" <<rescueDate[2] <<endl
		<<location <<endl
		<<injuryDescription <<endl
		<<healthScore <<endl
		<<vetName <<endl;
	saveData.close();
	
}

void generateID(char* animalID, int ID_size, ifstream& animalsDetails)
{
    int idNum = 1;
    bool found = true;

    while (found) 
	{
    	char temp[] = {"A-2025-"};
    	for(int i=0 ; temp[i]!='\0' ; i++)
    		animalID[i] = temp[i];

        animalID[7] = (idNum / 100) % 10 + '0';
        animalID[8] = (idNum / 10) % 10 + '0';
        animalID[9] = idNum % 10 + '0';
        animalID[10] = '\0';

        animalsDetails.clear();
        animalsDetails.seekg(0, ios::beg);

        char fileID[ID_size];
        found = false;

        while (!animalsDetails.eof()) 
		{
            animalsDetails.getline(fileID, ID_size);
            if (fileID[0] == '\0') 
				break;

            if (same(animalID, fileID, ID_size))
			{
				skip(6 , animalsDetails);
                idNum++;
                found = true;
                break;
            } 
			else 
				skip(6 , animalsDetails);
        }
    }
}

void validType(char* type, int size)
{
	bool valid = false;
	while(!valid)
	{
		cin.getline(type, size);
		toLower(type);
		if(type[0] == 'o' && type[1] == 'w' && type[2] == 'l' && type[3] == '\0')
			valid = true;
		else if(type[0] == 'd' && type[1] == 'e' && type[2] == 'e' && type[3] == 'r' && type[4] == '\0')
			valid = true;
		else if(type[0] == 'h' && type[1] == 'a' && type[2] == 'w' && type[3] == 'k' && type[4] == '\0')
			valid = true;
		else if(type[0] == 'f' && type[1] == 'o' && type[2] == 'x' && type[3] == '\0')
			valid = true;
		else if(type[0] == 't' && type[1] == 'u' && type[2] == 'r' && type[3] == 't' && type[4] == 'l' && type[5] == 'e' && type[6] == '\0')
			valid = true;
		else
			cout<<"invalid animal type!" <<endl
				<<"Enter again: ";
	}
}

void toLower(char* word)
{
	for (int i = 0; word[i] != '\0'; ++i)
		if (word[i] >= 'A' && word[i] <= 'Z')
			word[i] = word[i] + 32;
}


bool same(char* operand1 , char* operand2, int size)
{
	bool equal = false;
	for(int i=0 ; i<size ; i++)
	{
		if(*(operand1+i) == *(operand2+i))
			equal = true;
		else if(*(operand1+i) == '\0' || *(operand2+i) == '\0')
		{
			equal = true;
			break;
		}
		else
		{
			equal = false;
			break;
		}	
	}
	return equal;
}

void skip(int linesNo, ifstream& file)
{
	for(int i=0 ; i<linesNo ; i++)
		file.ignore(1000 , '\n');
}

void copyarr(char* operand1 , char* operand2 , int size)
{
	for(int i=0 ; operand2[i]!='\0' ; i++)
		operand1[i] = operand2[i];
}

void checkHabitat(char* habitatType, int habitat_size, char* animalType)
{
	char hawk[] = "hawk", fox[] = "fox", owl[] = "owl", deer[] = "deer", turtle[] = "turtle";
	char forest[] = "forest", river[] = "river", hills[] = "hills", desert[] = "desert";
    bool check = false;
    toLower(animalType);
    toLower(habitatType);

    while (!check)
    {
        if (
            (same(animalType, hawk, sizeof(hawk)) ||
             same(animalType, fox,  sizeof(fox))  ||
             same(animalType, owl,  sizeof(owl))) &&
            (same(habitatType, forest, sizeof(forest)) ||
             same(habitatType, river,  sizeof(river))  ||
             same(habitatType, hills,  sizeof(hills))  ||
             same(habitatType, desert, sizeof(desert)))
           )
        {
            check = true;
        }
        else if (
            same(animalType, deer, sizeof(deer)) &&
            (same(habitatType, forest, sizeof(forest)) ||
             same(habitatType, river,  sizeof(river))  ||
             same(habitatType, hills,  sizeof(hills)))
           )
        {
            check = true;
        }
        else if (
            same(animalType, turtle, sizeof(turtle)) &&
            same(habitatType, river, sizeof(river))
           )
        {
            check = true;
        }
        else
        {
            cout << "Invalid habitat!" << endl;
            cout << "Enter again: ";
            charValid(habitatType, habitat_size);
            toLower(habitatType);
        }
    }
}

void report()
{
	int rescuedCount = 0;
	int releasedCount = 0;
	const int ID_size = 11;
	const int status_size = 20;
	char tempID[ID_size];
	char tempStatus[status_size] = {'\0'};
	
	ifstream rescueData ("rescue_animal.txt");
	while(rescueData.getline(tempID , ID_size))
	{
		skip(6 , rescueData);
		rescuedCount++;
	}
	rescueData.close();
	
	ifstream releaseData("release_log.txt");
	char status[] = "released";
	while(releaseData.getline(tempStatus , status_size))
	{
		if( same(tempStatus , status , sizeof(status) / sizeof(status[0]) ) )
		{
			releasedCount++;
		}
	}
	releaseData.close();
	
	cout<<"Total Animal Rescued: " <<rescuedCount <<endl
		<<"Released animals: " <<releasedCount <<endl
		<<"Remaining: " <<rescuedCount-releasedCount <<endl;
	
	ofstream report("report_monthly.txt" , ios::app);
	report<<"Total Animal Rescued: " <<rescuedCount <<endl
		<<"Released animals: " <<releasedCount <<endl
		<<"Remaining: " <<rescuedCount-releasedCount <<endl;	
	
	report.close();
}

void updateTreatment()
{
    const int ID_size = 12;
    const int vitals_size = 30;
    const int status_size = 25;
    const int type_size = 10;

    char animalID[ID_size];
    char animalType[type_size];
    char feeding[vitals_size];
    char therapy[vitals_size];
    char medication[vitals_size];
    int healthScore = 0;
    char status[status_size] = {'\0'};
    char fileAnimalID[ID_size];
    bool replaced = false;
    bool found = false;

    cout << "Daily Treatment Update___________________" <<endl <<endl;
    
    cout << "Enter Animal ID: ";
    cin.getline(animalID, ID_size);
    
    ifstream check("rescue_animal.txt");
    while( check.getline(fileAnimalID, ID_size) )
    {
    	check.getline(animalType , type_size);
    	skip(5 , check);
    	if(same(animalID, fileAnimalID, ID_size))
    	{
    		found = true;
    		cout << "Feeding: ";
		    charValid(feeding, vitals_size);
		    cout << "Therapy: ";
		    charValid(therapy, vitals_size);
		    cout << "Medication: ";
		    charValid(medication, vitals_size);
		    cout << "Update Health Score: ";
		    healthScore = numValid(100, 0);
		    cin.ignore();
		
		    if (healthScore <= 90) 
			{
		        char temp[] = "Under medication";
		        copyarr(status, temp, status_size);
		    }
			else
			{
		        char temp[] = "Ready to release";
		        copyarr(status, temp, status_size);
		
		        ofstream releaseAnimal("release_log.txt", ios::app);
		        releaseAnimal << animalID << endl
		        			  << animalType <<endl
		                      << status << endl << endl;
		        releaseAnimal.close();
		    }
		
		    ifstream loadData("treatment_log.txt");
		    ofstream file("temp.txt");
		
		    if (loadData.is_open()) 
			{
		        char bufID[ID_size], buf1[vitals_size], buf2[vitals_size], buf3[vitals_size], bufStatus[status_size];
		        int bufScore;
		
		        while (loadData.getline(bufID, ID_size)) 
				{
		            loadData.getline(buf1, vitals_size);
		            loadData.getline(buf2, vitals_size);
		            loadData.getline(buf3, vitals_size);
		            loadData >> bufScore;
		            loadData.ignore();
		            loadData.getline(bufStatus, status_size);
		
		            if (!replaced && same(bufID, animalID, ID_size))
					{
		                file << animalID <<endl
		                     << feeding <<endl
		                     << therapy <<endl
		                     << medication <<endl
		                     << healthScore <<endl
		                     << status <<endl;
		                replaced = true;
		            }
					else
					{
		                file << bufID <<endl
		                     << buf1 <<endl
		                     << buf2 <<endl
		                     << buf3 <<endl
		                     << bufScore <<endl
		                     << bufStatus <<endl;
		            }
		        }
		        loadData.close();
		    }
		
		    if (!replaced)
			{
		        file << animalID <<endl
		             << feeding <<endl
		             << therapy <<endl
		             << medication <<endl
		             << healthScore <<endl
		             << status <<endl;
		    }
		
		    file.close();
		    break;
		}
	}
	check.close();
    
    remove("treatment_log.txt");
    rename("temp.txt", "treatment_log.txt");
	if(found)
	{
		if(replaced)
    		cout<<"Record updated!" <<endl;
	    else
			cout<<"New record added!" <<endl;
	}
	else
		cout<<"Not found!" <<endl;
    
}

void scheduleRelease()
{
    const int ID_size = 12;
    const int habitat_size = 20;
    const int type_size = 20;
    const int current_year = 2025;

    char animalID[ID_size];
    char fileAnimalID[ID_size];
    char habitat[habitat_size];
    char animalType[type_size];
    
    cout << "Schedule Release___________________" <<endl <<endl;
    cout << "Enter Animal ID: ";
    cin.getline(animalID, ID_size);
    
    ifstream releaseRecord("release_log.txt");
    ifstream fin("release_log.txt");
	ofstream fout("temp.txt");
	bool found = false;
	
	while( releaseRecord.getline(fileAnimalID, ID_size) )
	{	
		releaseRecord.getline(animalType, type_size);
		skip(3 , releaseRecord);

		if(same(animalID, fileAnimalID, ID_size))
		{
			found = true;
			
			cout << "Enter Habitat: ";
		    charValid(habitat, habitat_size);
			checkHabitat(habitat, habitat_size, animalType);
		
		    cout << "Enter release Date:";
		    int releaseDate[3];
		    releaseDate[0] = numValid(30, 1);
		    releaseDate[1] = numValid(12, 1);
		    releaseDate[2] = numValid(current_year, current_year);
		    cin.ignore();
		
		    
		    bool found = false;
		
		    if (fin.is_open())
			{
		        char bufID[ID_size], bufType[type_size], bufHab[habitat_size], bufDate[15];
		
		        while (fin.getline(bufID, ID_size))
				{
		            fin.getline(bufType, type_size);
		            fin.getline(bufHab, habitat_size);
		            fin.getline(bufDate, 15);
		
		            if (!found && same(bufID, animalID, ID_size))
					{
		                fout << bufID <<endl
		                     << bufType <<endl
		                     << habitat <<endl
		                     << releaseDate[0] << "/" << releaseDate[1] << "/" << releaseDate[2] <<endl;
		                found = true;
		            }
					else
					{
		                fout << bufID <<endl
		                     << bufType <<endl
		                     << bufHab <<endl
		                     << bufDate <<endl;
		            }
		        }
		
		        fin.close();
		    }
		}
}

    if (!found)
        cout << "Animal ID not found!" <<endl;

    fout.close();
    remove("release_log.txt");
    rename("temp.txt", "release_log.txt");
}

