/*
Name: Nguyễn Huỳnh Minh Tuyết 
ID:24110144
Date: 12/9/2025
Project: Small Clinic Management System
*/

#include<iostream>
#include<vector>
using namespace std;

class Patient{
    protected:
    string name;
    int age;
    string ID;
    vector<string> medicalHistory; // Danh sách lịch sử khám bệnh

    public:
    Patient(string n, int a, string id){
        name=n;
        age=a;
        ID=id;
    }

    // Hàm thêm một bản ghi khám bệnh mới
    void addMedicalRecord(string record){
        medicalHistory.push_back(record);   // Thêm bản ghi vào danh sách
    }

    // Hàm hiển thị lịch sử khám bệnh
    // đánh dấu ảo để lớp con ghi đè
    virtual void displayMedicalHistory() const {
        cout<<"Medical History of "<<name<<":"<<endl;
        for(const string& record : medicalHistory){
            cout<<"- "<<record<<endl;
        }
    }

    void setName(string n){name=n;}
    void setAge(int a){age=a;}
    void setID(string id){ID=id;}
    string getName() const {return name;}
    string getID() const {return ID;}
    int getAge() const {return age;}
   


};

class Appointment{

    protected:
    string date; 
    string time; 
    string reason; 
    string status; // (scheduled, completed, or canceled)
    // để kết nối lịch hẹn giữa bệnh nhân và bác sĩ
    string patientID;
    string doctorID;

    public:
    Appointment(string d, string t, string r,string s,string pid, string did){
        date=d;
        time=t;
        reason=r;
        status=s;
        patientID=pid;
        doctorID=did;
    }


    void setDate(string d){date=d;}
    void setTime(string t){time=t;}
    void setReason(string r){reason=r;}
    void setStatus(string s){status=s;}
    void setPatientID(string pid){patientID=pid;}
    void setDoctorID(string did){doctorID=did;}

    string getDate(){return date;}
    string getTime(){return time;}
    string getReason(){return reason;}
    string getStatus(){return status;}
    string getPatientID() {return patientID;}
    string getDoctorID(){return doctorID;}

    void displayAppointment() const {
        cout<<"Appointment Details:"<<endl;
        cout<<"Date: "<<date<<endl;
        cout<<"Time: "<<time<<endl;
        cout<<"Reason: "<<reason<<endl;
        cout<<"Status: "<<status<<endl;
        cout<<"Patient ID: "<<patientID<<endl;
        cout<<"Doctor ID: "<<doctorID<<endl;
    }
};

class ChronicPatient: public Patient{
    protected:
    string conditionType; // Loại bệnh mãn tính
    string lastCheckupDate; // Ngày kiểm tra sức khỏe gần nhất

    public:
    ChronicPatient(string n, int a, string id, string ct, string lcd)
    :Patient(n,a,id) // Gọi constructor của lớp cha
    {
        conditionType=ct;
        lastCheckupDate=lcd;
    }

    void setConditionType(string ct){conditionType=ct;}
    void setLastCheckupDate(string lcd){lastCheckupDate=lcd;}
    string getConditionType(){return conditionType;}
    string getLastCheckupDate(){return lastCheckupDate;}
    
    // Ghi đè phương thức hiển thị lịch sử khám bệnh để thêm thông tin
    void displayMedicalHistory() const override {
        cout << "Chronic Patient Medical History of " << name << " (" << conditionType << "):" << endl;
        cout << "Last check-up date: " << lastCheckupDate << endl;
        for(const string& record : medicalHistory){
            cout << "- " << record << endl;
        }
    }

    // Check lịch hẹn định kỳ đối với bệnh nhân có bệnh mãn tính
    // có thể một tháng kiểm tra lại, hoặc cần kiểm tra thường xuyên 
    bool needsRegularCheckup(const string& currentDate) {

        return currentDate > lastCheckupDate; // Nếu ngày hiện tại sau ngày kiểm tra gần nhất, cần kiểm tra lại
    }



};



class Doctor{
    protected:
    string name;
    string ID;
    string specialty; // Chuyên khoa
    vector<Appointment> appointments; // Danh sách lịch hẹn

    public:
    Doctor(string n, string id, string sp){
        name=n;
        ID=id;
        specialty=sp;
    }

    void setName(string n){name=n;}
    void setID(string id){ID=id;}
    void setSpecialty(string sp){specialty=sp;}
    string getName() const {return name;}
    string getID() const {return ID;}
    string getSpecialty() const {return specialty;}



    // Thêm lịch hẹn mới
    void addAppointment(const Appointment& app){
        appointments.push_back(app);
    }

    // Hiển thị tất cả lịch hẹn của bác sĩ
    void displayAppointments() const {
        cout<<"Appointments for Dr. "<<name<<":"<<endl;
        for(const Appointment& app : appointments){
            app.displayAppointment();
            cout<<"---------------------"<<endl;
        }
    }
 
};

class Operation { // Quản lý tổng thể hệ thống phòng khám
    private:
    vector<Patient> patients;
    vector<Doctor> doctors;
    vector<Appointment> appointments;

    public:
    void addPatient(const Patient& p){
        patients.push_back(p);
    }
    void addDoctor(const Doctor& d){
        doctors.push_back(d);
    }
    void addAppointment(const Appointment& app){
        appointments.push_back(app);
    }

    // Đặt lịch khám 
    void scheduleAppointment(const string& patientID, const string& doctorID, const string& date, const string& time, const string& reason){
        // Tạo một đối tượng Appointment mới với trạng thái "scheduled"
        Appointment newApp(date, time, reason, "Scheduled", patientID, doctorID);
        appointments.push_back(newApp);

        // Cập nhật lịch hẹn cho bác sĩ
        for(Doctor& doc : doctors){ // Duyệt qua danh sách bác sĩ
            if(doc.getID() == doctorID){ // Tìm bác sĩ theo ID
                doc.addAppointment(newApp); // Thêm lịch hẹn vào danh sách của bác sĩ
                break;
            }
        }
    }

    // Hủy lịch hẹn
    void cancelAppointment(const string& patientID, const string& doctorID, const string& date, const string& time){
        for(Appointment& app : appointments){
            if(app.getPatientID() == patientID && app.getDoctorID() == doctorID && app.getDate() == date && app.getTime() == time){
                app.setStatus("Canceled");
                break;
            }
        }
    }

    // Hiển thị thông tin bệnh nhân
    void displayPatientInfo(const string& patientID){
        for(const Patient& p : patients){
            if(p.getID() == patientID){
                cout<<"Patient Info:"<<endl;
                cout<<"Name: "<<p.getName()<<endl;
                cout<<"ID: "<<p.getID()<<endl;
                cout<<"Age: "<<p.getAge()<<endl;
                p.displayMedicalHistory();
                break;
            }
        }
    }

    //Hiển thị thông tin bác sĩ 
    void displayDoctorInfo(const string& doctorID){
        for(const Doctor& d : doctors){
            if(d.getID() == doctorID){
                cout<<"Doctor Info:"<<endl;
                cout<<"Name: "<<d.getName()<<endl;
                cout<<"ID: "<<d.getID()<<endl;
                cout<<"Specialty: "<<d.getSpecialty()<<endl;
                d.displayAppointments();
                break;
            }
        }
    }

    //Hiển thị tất cả lịch hẹn
    void displayAllAppointments(){
        cout<<"All Appointments:"<<endl;
        for(const Appointment& app : appointments){
            app.displayAppointment();
            cout<<"---------------------"<<endl;
        }
    }


};


int main() {
    Operation clinic;

    // Thêm bệnh nhân thường
    Patient p1("Nguyen Van A", 30, "P001");
    p1.addMedicalRecord("Khám tổng quát 2024");
    clinic.addPatient(p1);

    // Thêm bệnh nhân mãn tính
    ChronicPatient cp1("Tran Thi B", 55, "P002", "Tiểu đường", "2025-06-01");
    cp1.addMedicalRecord("Khám định kỳ tháng 6/2025");
    clinic.addPatient(cp1);

    // Thêm bác sĩ
    Doctor d1("Le Van C", "D001", "Nội tổng quát");
    Doctor d2("Pham Thi D", "D002", "Nội tiết");
    clinic.addDoctor(d1);
    clinic.addDoctor(d2);

    // Đặt lịch hẹn cho bệnh nhân thường với bác sĩ
    clinic.scheduleAppointment("P001", "D001", "2025-09-15", "09:00", "Khám sức khỏe định kỳ");

    // Đặt lịch hẹn cho bệnh nhân mãn tính với bác sĩ chuyên khoa
    clinic.scheduleAppointment("P002", "D002", "2025-09-20", "10:30", "Tái khám tiểu đường");

    // Hiển thị thông tin bệnh nhân
    cout << "\n--- Thông tin bệnh nhân P001 ---\n";
    clinic.displayPatientInfo("P001");

    cout << "\n--- Thông tin bệnh nhân P002 ---\n";
    clinic.displayPatientInfo("P002");

    // Hiển thị thông tin bác sĩ
    cout << "\n--- Thông tin bác sĩ D001 ---\n";
    clinic.displayDoctorInfo("D001");

    cout << "\n--- Thông tin bác sĩ D002 ---\n";
    clinic.displayDoctorInfo("D002");

    // Hiển thị tất cả lịch hẹn
    cout << "\n--- Tất cả lịch hẹn ---\n";
    clinic.displayAllAppointments();

    // Hủy một lịch hẹn
    clinic.cancelAppointment("P001", "D001", "2025-09-15", "09:00");

    // Hiển thị lại tất cả lịch hẹn sau khi hủy
    cout << "\n--- Lịch hẹn sau khi hủy ---\n";
    clinic.displayAllAppointments();

    return 0;
}
