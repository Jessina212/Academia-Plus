#include<iostream>
#include<cstring>
#include<fstream>
#include<map>

using namespace std;

const int n=10;
const int tot_marks_sub=100;
const int tot_marks_assignment=100;

class Student{
    protected:
        string name;
        long int roll_no;
        int no_of_sub;
        string *sub_names;
    public:
        Student(string name, long int roll_no, int no_of_sub, string *sub_names);
        string getName();
        long int getRollNo();
        string* getSubNames();
        int getNoOfSub();
};

Student::Student(string name, long int roll_no, int no_of_sub, string *sub_names){
    this->name = name;
    this->roll_no = roll_no;
    this->no_of_sub = no_of_sub;
    this->sub_names = new string[no_of_sub];
    for(int i=0; i<no_of_sub; i++){
        this->sub_names[i] = sub_names[i];
    }
}

string Student::getName(){
    return name;
}

long int Student::getRollNo(){
    return roll_no;
}

int Student::getNoOfSub(){
    return no_of_sub;
}

string* Student::getSubNames(){
    return sub_names;
}

class Grade;

class Report{
    public:
        static void improvement_report(Grade &g);
        static void teacher_report(Grade &g);
};

class Grade: public Student{
    protected:
        int *curr_marks;
        int *curr_assignment;
        map<string,int> time_map;
    public:
        Grade(string name, int roll_no, int no_of_sub, string *sub_names, int *curr_mark, int *curr_assignment);
        int min_marks();
        void time_alloc();
        void time_alloc_min();

        int * getCurrMarks();
        int * getCurrAssignment();

        char calculate_grade(int total);
        map<string, int> get_time_map();
        
};

map<string, int> Grade::get_time_map()
{
    return time_map;
}

Grade::Grade(string name, int roll_no, int no_of_sub, string *sub_names, int *curr_mark, int *curr_assignment)
: Student(name, roll_no, no_of_sub, sub_names)
{
    this->curr_marks = curr_mark;
    this->curr_assignment = curr_assignment;
}

int * Grade::getCurrMarks(){
    return curr_marks;
}

int * Grade::getCurrAssignment(){
    return curr_assignment;
}

int Grade::min_marks(){
    int min = curr_marks[0]+curr_assignment[0];
    for(int i=1; i<no_of_sub; i++){
        if(curr_marks[i]+curr_assignment[i] < min){
            min = curr_marks[i]+curr_assignment[i];
        }
    }
    return min;
}

void Grade::time_alloc()
{
    for(int i=0; i<no_of_sub; i++){
        time_map[sub_names[i]] = n/no_of_sub; 
    }
}

void Grade::time_alloc_min()
{
    int min = min_marks();
    for(int i=0; i<no_of_sub; i++){
        if(curr_marks[i]+curr_assignment[i] == min){
            time_map[sub_names[i]] = n/no_of_sub+2; 
        }
        else{
            time_map[sub_names[i]] = n/no_of_sub-2/no_of_sub; 
        }
    }
    for(auto &entry : time_map){
        cout<<"Time allocated for "<<entry.first<<" : "<<entry.second<<endl;
    }
}

char Grade::calculate_grade(int total){
    if(total >= 180) 
    {
        return 'A';
    }
    else if(total >= 150) 
    {
        return 'B';
    }
    else if(total >= 120) 
    {
        return 'C';
    }
    else 
    {
        return 'F';
    }
}

void Report:: improvement_report(Grade &g)
{
    ofstream fout("Improvement_Report.txt", ios::app);
    if(!fout){
        cout<<"Error opening Improvement_Report.txt"<<endl;
        return;
    }
    fout<<"Subject-wise Improvement Report Card\n";
    fout<<"-------------------------------------\n";
    fout<<"Student Name: "<<g.getName()<<endl;
    fout<<"Roll Number: "<<g.getRollNo()<<endl;
    fout<<"-------------------------------------\n";
    for(int i=0; i<g.getNoOfSub(); i++){
        if(g.getCurrMarks()[i]+g.getCurrAssignment()[i] == g.min_marks()){
            fout<<"Subject: "<<g.getSubNames()[i]<<endl;
            fout<<"Current Marks: "<<g.getCurrMarks()[i]<<endl;
            fout<<"Current Assignment Marks: "<<g.getCurrAssignment()[i]<<endl;
            fout<<"Total Marks: "<<g.getCurrMarks()[i]+g.getCurrAssignment()[i]<<endl;
            fout<<"Time Allocated: "<<g.get_time_map()[g.getSubNames()[i]]<<endl;
            fout<<"Percentage: "<<(float)(g.getCurrMarks()[i]+g.getCurrAssignment()[i])/(tot_marks_sub+tot_marks_assignment)*100<<"%"<<endl;
            fout<<"Grade: "<<g.calculate_grade(g.getCurrMarks()[i]+g.getCurrAssignment()[i])<<endl;
            fout<<"Improvement Needed: "<<(tot_marks_sub+tot_marks_assignment) - (g.getCurrMarks()[i]+g.getCurrAssignment()[i])<<endl;
            fout<<"-------------------------\n";
        }
    }
}

void Report::teacher_report(Grade &g){
    ofstream fout("Teacher_Report.txt", ios::app);
    if(!fout){
        cout<<"Error opening Teacher_Report.txt"<<endl;
        return;
    }
    fout<<"----------------------------------------------\n";
    fout<<"Subject-wise Teacher Report Card\n";
    fout<<"Student Name: "<<g.getName()<<endl;
    fout<<"Roll Number: "<<g.getRollNo()<<endl;
    fout<<"--------------------------------\n";
    for(int i=0; i<g.getNoOfSub(); i++){
        fout<<"Subject: "<<g.getSubNames()[i]<<endl;
        fout<<"Current Marks: "<<g.getCurrMarks()[i]<<endl;
        fout<<"Current Assignment Marks: "<<g.getCurrAssignment()[i]<<endl;
        fout<<"Total Marks: "<<g.getCurrMarks()[i]+g.getCurrAssignment()[i]<<endl;
        fout<<"Percentage: "<<(float)(g.getCurrMarks()[i]+g.getCurrAssignment()[i])/(tot_marks_sub+tot_marks_assignment)*100<<"%"<<endl;
        fout<<"Grade: "<<g.calculate_grade(g.getCurrMarks()[i]+g.getCurrAssignment()[i])<<endl;
        fout<<"-------------------------\n";
    }   
}

int main()
{
    int no_of_sub;
    string student_name;
    string *sub_names;
    int *curr_marks;
    int *curr_assignment;
    cout<<"Enter the student name: ";
    getline(cin, student_name);
    cout<<"Enter Student's Roll Number: ";
    int roll_number;
    cin>>roll_number;
   
    
    cout<<"Enter the number of subjects: ";
    cin>>no_of_sub;


    sub_names = new string[no_of_sub];
    cout<<"Enter the names of the subjects: ";
    for(int i=0; i<no_of_sub; i++){
        cin>>sub_names[i];
    }

    curr_marks = new int[no_of_sub];
   
    for(int i=0; i<no_of_sub; i++){
        cout<<"Enter the current marks obtained in the subject "<<sub_names[i]<<": ";
        cin>>curr_marks[i];
    }

    curr_assignment = new int[no_of_sub];
    for(int i=0; i<no_of_sub; i++){
        cout<<"Enter the current marks obtained in assignments for "<<sub_names[i]<<": ";
        cin>>curr_assignment[i];
    }
    Grade g(student_name, roll_number, no_of_sub, sub_names, curr_marks, curr_assignment);
    g.time_alloc();
    cout<<"Time allocation based on minimum marks:\n";
    g.time_alloc_min();
    Report::teacher_report(g);
    Report::improvement_report(g);
    cout<<"Please open files Teacher_Report.txt and Improvement_Report.txt to view the reports."<<endl;
    return 0;
}