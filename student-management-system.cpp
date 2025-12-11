
#include<iostream>
#include<fstream>
#include<string>
#include<iomanip>

using namespace std;

//VARIABLES
const int  max_students = 50;
const int  max_days = 30;
int        roll_no[max_students];
int        marks[max_students][3];
float      average[max_students];
char       grade[max_students];
bool       attendance[max_students][max_days];
string     names[max_students];
int        total[max_students];
int        no_of_students = 0;
int        Total_attendance_days = 0;
int        present_days[max_students] = { 0 };
float      present_percentage[max_students] = { 0 };
int        absent_days[max_students] = { 0 };


//HELPING FUNTIONS

//see if the roll no is avalaible or not 
int check_rollno(int roll) {
	for (int student_id = 0; student_id < no_of_students; student_id++) {
		if (roll_no[student_id] == roll) {
			return student_id;//student with this roll no already exists
		}
	}
	return -1;//student with this roll no not found 
}

//total 
int cal_total(int m1, int m2, int m3) {
	return m1 + m2 + m3;

}
//average
float cal_average(int m1, int m2, int m3) {
	return (m1 + m2 + m3) / 3.0;
}
//giving grade
char cal_grade(int m1, int m2, int m3) {
	float percentage;
	percentage = (m1 + m2 + m3) / 300.0 * 100;

	if (percentage >= 85)
	{
		return 'A';
	}
	else if (percentage >= 70)
	{
		return 'B';
	}
	else if (percentage >= 50)
	{
		return 'C';
	}
	else { return 'F'; }
}
//Calculating attendance (present ,absent, present percentage)
void cal_attendance() {
	//temporay varibales to count the absent and presnt days as we have to reset them to avoid confusion

	for (int student_id = 0; student_id < no_of_students; student_id++) {
		int temp_present_counter = 0;
		int temp_absent_counter = 0;
		for (int days = 0; days < Total_attendance_days; days++) {

			if (attendance[student_id][days] == true) {
				temp_present_counter++;
			}
			else {
				temp_absent_counter++;
			}


		}
		present_days[student_id] = temp_present_counter;
		absent_days[student_id] = temp_absent_counter;
		present_percentage[student_id] = (temp_present_counter / (float)Total_attendance_days) * 100;
	}
}


//MAIN FUNTIONS

void add_student() {
	cout << "--------------------------------------------------" << endl;
	//see if roll no are avalibale or students are full.
	if (no_of_students >= max_students) {
		cout << "Students are full." << endl;
		return;
	}

	//Take the roll no from users.
	int roll;
	cout << "Enter Required Roll No" << endl;
	cin >> roll;

	//using check roll to see if the required roll no is avaliable or not 
	if (check_rollno(roll) != -1) {
		cout<< "This Roll No has already been assigned" << endl;
		return;
	}
	else {
		roll_no[no_of_students] = roll;
		cout << "\nEnter your name." << endl;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		getline(cin, names[no_of_students]);

		//take the marks from the user in three subjects
		int m[3];
		cout << "\nEnter Marks of three subjects." << endl;
		for (int i = 0; i < 3; i++) {
			cin >> m[i];
			if (m[i] < 0 || m[i]>100) {
				cout << "Invalid marks" << endl;
				return;
			}
			else {
				marks[no_of_students][i] = m[i];
			}
		}

		
		total[no_of_students] = cal_total(m[0], m[1], m[2]);
		average[no_of_students] = cal_average(m[0], m[1], m[2]);
		grade[no_of_students] = cal_grade(m[0], m[1], m[2]);

		cout << "\nTotal:   " << total[no_of_students] << endl;;
		cout << "Average: " << average[no_of_students] << endl;;
		cout << "Grade:   " << grade[no_of_students]   << endl;;

		no_of_students++;
	}
	cout << "--------------------------------------------------" << endl;
}
void mark_attendance() {

	cout << "--------------------------------------------------" << endl;

	//attendance check;
	bool marked = false;
	for (int student_id = 0; student_id < no_of_students; student_id++) {
		if (attendance[student_id][Total_attendance_days] == true) {
			marked = true;
		}
	}
	cout<< "         Marking Attendance for Day:  " << Total_attendance_days + 1 << endl;//currect day attendance

	//display marked if attendance was taken for that day
	if (marked == true) {
		cout << "\nAttendance has already been marked for the day" << endl;
	}
	for (int student_id = 0; student_id < no_of_students; student_id++) {
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		char take_attendance;

		cout << "\nIs  " << names[student_id] << "  Present/Absent. Enter (P/A) respectively." << endl;
		cin >> take_attendance;
		if (take_attendance == 'p' || take_attendance == 'P') {
			attendance[student_id][Total_attendance_days] = true;
			cout<< "\nPresent Marked" << endl;
		}
		else {
			attendance[student_id][Total_attendance_days] = false;
			cout <<"\nAbsent Marked" << endl;
		}

	}
	Total_attendance_days++;
	cout << "--------------------------------------------------" << endl;
}
void display_attendance() {
	cout << "--------------------------------------------------" << endl;
	//First we will take the users roll no 
	int roll;
	cout << "Enter the your roll no to display the attendance"   << endl;
	cin >> roll;

	//we take the index of that roll no to access the data related to that student easily using check roll funtion
	int student_id = check_rollno(roll);//roll no is checked and its index is assigned to the studnet id.

	//displaying attendance for that specfic students id

	cout << "\n   Attendance of Student: " << names[student_id]  << endl<<endl;
	for (int day = 0; day < Total_attendance_days; day++) {
		if (attendance[student_id][day] == true) {
			cout << "Day:  " << day + 1 << " Present"           << endl;
		} 
		else {
			cout << "Day:  " << day + 1 <<   " Absent"            << endl;
		}
	}


	cout << "--------------------------------------------------"  << endl;

}
void  display_attendance_percentage_report() {
	cout << "--------------------------------------------------"  << endl;
	cal_attendance();
	for (int student_id = 0; student_id < no_of_students; student_id++) {

		if (present_percentage[student_id] >= 75) {
			cout << "\033[42m"    << "Name: " << names[student_id] << "     " << "Attendance Percentage:  " << present_percentage[student_id] << "\033[0m" << endl<<endl;
		}
		else {
			cout << "\033[37;41m" << "Name: " << names[student_id] << "     " << "Attendance Percentage:  " << present_percentage[student_id] << "\033[0m" << endl<<endl;
		}
	}
	cout << "--------------------------------------------------" << endl;
}
void display_all_students_record() {

	cout << "--------------------------------------------------" << endl;

	for (int student_id = 0; student_id < no_of_students; student_id++) {
		cout << endl;
		if (roll_no[student_id] == -1) { cout << "No Records Found" << endl; }
		else {
			cout << "          Student: " << student_id + 1                           << endl;
			cout << "Name:                         " << names[student_id]             << endl;
			cout << "Roll No:                      " << roll_no[student_id]           << endl;
			cout << "First Subject Marks:          " << marks[student_id][0]          << endl;
			cout << "Second Subject Marks:         " << marks[student_id][1]          << endl;
			cout << "Third Subject Marks:          " << marks[student_id][2]          << endl;
			cout << "Total:                        " << total[student_id]             << endl;
			cout << "Average:                      " << average[student_id]           << endl;
			cout << "Grade:                        " << grade[student_id]             << endl;
			cal_attendance();
			cout << "Attendance Percentage:       " << present_percentage[student_id] << endl;
			cout << endl;
		}
	}

	cout << "--------------------------------------------------" << endl;

}
void  search_student_record() {
	cout << "--------------------------------------------------" << endl;
	int roll;
	cout << "Enter the Roll No to access students record." << endl<<endl;
	cin >> roll;
	int student_id = check_rollno(roll);
	if (student_id == -1) { cout << "No Records Found" << endl; }
	else {
		cout << "        ACADEMIC RECORD " << endl;
		cout << "Name:                         " << names[student_id] << endl;
		cout << "Roll No:                      " << roll_no[student_id] << endl;
		cout << "First Subject Marks:          " << marks[student_id][0] << endl;
		cout << "Second Subject Marks:         " << marks[student_id][1] << endl;
		cout << "Third Subject Marks:          " << marks[student_id][2] << endl;
		cout << "Total:                        " << total[student_id] << endl;
		cout << "Average:                      " << average[student_id] << endl;
		cout << "Grade:                        " << grade[student_id] << endl << endl;

		cout << "        ATTENDANCE DETAILS " << endl;
		//calcultes the present days and percentage for a specfic student.
		cal_attendance();
		cout << "Present Days:                 " << present_days[student_id] << endl;
		cout << "Absent Days:                  " << absent_days[student_id] << endl;
		cout << "Present Percentage:           " << present_percentage[student_id] << endl;
	}

	cout << "--------------------------------------------------" << endl;
}
void  update_student_marks() {


	cout << "--------------------------------------------------" << endl;

	int roll;
	cout << "Enter your roll no to update your marks" << endl;
	cin >> roll;
	int student_id = check_rollno(roll);
	char change_marks;

	int m[3];


	for (int i = 0; i < 3; i++) {
		cout << "\nDo you want to update Subject" << i + 1 << " Marks. Enter (y/n)" << endl;
		cin >> change_marks;
		if (change_marks == 'y' || change_marks == 'Y') {
			cout << "\nEnter marks for subject:  " << i + 1 << endl;
			cin >> m[i];
			if (m[i] < 0 || m[i]>100)
			{
				cout << "Invalid marks" << endl;
			}
			else {
				marks[student_id][i] = m[i];
			}
		}
		else {
			cout << "\nMarks of Subject: " << i + 1 << " Remains same" << endl;
		}
	}

	cout << "--------------------------------------------------" << endl;

}
void delete_student_record() {

	cout << "--------------------------------------------------" << endl;

	int roll;
	cout << "Enter the roll no to delete the records of a student." << endl;
	cin >> roll;
	int student_id = check_rollno(roll);
	roll_no[student_id] = -1;//-1 shows that the roll no do not exists
	names[student_id] = " ";
	marks[student_id][0] = 0;
	marks[student_id][1] = 0;
	marks[student_id][2] = 0;
	average[student_id] = 0.0f;
	total[student_id] = 0;
	grade[student_id] = ' ';
	present_days[student_id] = 0;
	absent_days[student_id] = 0;
	present_percentage[student_id] = 0.0f;
	cout << "\nStudent: " << roll << "  Records have successfully been deleted." << endl;

	cout << "--------------------------------------------------" << endl;
}
void display_top3() {

	cout << "--------------------------------------------------" << endl;

	for (int i = 0; i < no_of_students; i++) {
		for (int j = 0; j < no_of_students - 1; j++) {
			if (total[j] < total[j + 1]) {
				//Swaping total marks
				int temp_total = total[j];
				total[j] = total[j + 1];
				total[j + 1] = temp_total;

				//Swaping Averages 
				float temp_average = average[j];
				average[j] = average[j + 1];
				average[j + 1] = temp_average;

				//Swaping present percentage 
				float temp_present_percentage = present_percentage[j];
				present_percentage[j] = present_percentage[j + 1];
				present_percentage[j + 1] = temp_present_percentage;

				// swaping present days
				float temp_present_days = present_days[j];
				present_days[j] = present_days[j + 1];
				present_days[j + 1] = temp_present_days;

				// swaping absent days
				float temp_absent_days = absent_days[j];
				absent_days[j] = absent_days[j + 1];
				absent_days[j + 1] = temp_absent_days;

				// swaping names
				string temp_names = names[j];
				names[j] = names[j + 1];
				names[j + 1] = temp_names;

				//Swaping roll_no
				int temp_roll = roll_no[j];
				roll_no[j] = roll_no[j + 1];
				roll_no[j + 1] = temp_roll;

				//Swaping grade
				char temp_grade = grade[j];
				grade[j] = grade[j + 1];
				grade[j + 1] = temp_grade;

				//Swaping marks but here we will use for loop to swap all three subjects marks
				for (int k = 0; k < 3; k++) {
					int temp_marks = marks[j][k];
					marks[j][k] = marks[j + 1][k];
					marks[j + 1][k] = temp_marks;

				}
			}
		}
	}
	cout << "       Top-3 Students" << endl << endl;
	for (int i = 0; i < 3; i++) {
		cout << i + 1 << "." << names[i] << "     " << "Total Marks: " << total[i] << "      " << "Grade: " << grade[i] << endl << endl;
	}
	cout << "--------------------------------------------------" << endl;
}
void display_grade_summary() {

	cout << "--------------------------------------------------" << endl;

	for (int student_id = 0; student_id < no_of_students; student_id++) {
		//using switch to display the grades
		switch (grade[student_id]) {

		case 'A': cout << "\033[42m" << "Name: " << names[student_id] << "      " << "Grade: " << grade[student_id] << "\033[0m" << endl << endl;
			break;
		case 'B':
		case 'C': cout << "\033[43m" << "Name: " << names[student_id] << "      " << "Grade: " << grade[student_id] << "\033[0m" << endl << endl;
			break;
		case 'F': cout << "\033[41m" << "Name: " << names[student_id] << "      " << "Grade: " << grade[student_id] << "\033[0m" << endl << endl;
			break;
		}
	}

	cout << "--------------------------------------------------" << endl;
}
void export_attendence() {
	ofstream myfile("studentdata.txt");
	if (!myfile) {
		cout << "Error in Opening the file" << endl;
	}
	else {
		myfile << "----------------------------------------------------------------------------------------" << endl;
		myfile << "                            RESULT SUMMARY" << endl << endl;
		myfile << left
			<< setw(20) << " Name "
			<< setw(15) << "Total"
			<< setw(15) << "Grade"
			<< setw(15) << "Status"
			<< endl << endl;

		for (int student_id = 0; student_id < no_of_students; student_id++) {


			myfile << left
				<< setw(20) << names[student_id]
				<< setw(15) << total[student_id]
				<< setw(15) << grade[student_id]
				<< setw(15) << (grade[student_id] == 'F' ? "Fail" : "Pass") << endl;
		}

		myfile << "----------------------------------------------------------------------------------------" << endl;

		myfile << "                            ATTENDANCE DETAILS" << endl << endl;


		myfile << left
			<< setw(20) << "Name"
			<< setw(15) << "Present-Days"
			<< setw(15) << "Absent-Days"
			<< setw(15) << "Present-Percentage"
			<< endl << endl;
		cal_attendance();
		for (int student_id = 0; student_id < no_of_students; student_id++) {


			myfile << left
				<< setw(20) << names[student_id]
				<< setw(15) << present_days[student_id]
				<< setw(15) << absent_days[student_id]
				<< setw(15) << present_percentage[student_id]
				<< endl << endl;
		}

		myfile << "----------------------------------------------------------------------------------------" << endl;
		myfile.close();
		cout << "Attendance Details and Result Summary has Successfully been Exported" << endl;
	}
}

int main() {
	cout << "             ***** WELCOME *****                           " << endl<<endl<<endl;
	
	char choose_again;
	int choice;
	do {
		cout << "          STUDENT MANAGEMENT SYSTEM                       " << endl;
		cout << endl<<endl;
		//Features

		cout << "Choose from (1-12) to perform an action                   " << endl;
		cout << endl;
		cout << "1.  Add a Student                                         " << endl;
		cout << "2.  Display all Students Records                          " << endl;
		cout << "3.  Search Academic & Attendance records of a Student     " << endl;
		cout << "4.  Update Students Marks                                 " << endl;
		cout << "5.  Delete Students Record                                " << endl;
		cout << "6.  Display Top-3 Students                                " << endl;
		cout << "7.  Grade Summary                                         " << endl;
		cout << "8.  Mark Attendence                                       " << endl;
		cout << "9.  Display Daily Attendence of a specfic student.        " << endl;
		cout << "10. Attendence Percentage Report of all students          " << endl;
		cout << "11. Export Attendence                                     " << endl;
		cout << "12. Exit                                                  " << endl;
		cout << endl;
		cin >> choice;
		cout << endl;
		//using switch to access the features
		switch (choice) {

		case 1:  add_student();                             break;
		case 2:  display_all_students_record();             break;
		case 3:  search_student_record();                   break;
		case 4:  update_student_marks();                    break;
		case 5:  delete_student_record();                   break;
		case 6:  display_top3();                            break;
		case 7:  display_grade_summary();                   break;
		case 8:  mark_attendance();                         break;
		case 9:  display_attendance();                      break;
		case 10: display_attendance_percentage_report();    break;
		case 11: export_attendence();                       break;
		case 12: cout << "GOODBYE" << endl; return 0;
        
		}

		cout << "\nWant to select again: Enter (y/n)." << endl;
		cin >> choose_again;
		cout << endl << endl << endl;
	} while (choose_again == 'y' || choose_again == 'Y');


	return 0;
}
