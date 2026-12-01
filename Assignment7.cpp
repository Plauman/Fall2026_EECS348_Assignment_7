// EECS 348 Assignment 7
// Author: Peter Lauman | Created: December 1, 2026
// Source: ChatGPT (all generated blocks); supplied Assignment7 SQL tables.
// Collaborators: no human collaborators identified; verify before submission.
// Input: KU MySQL username and password; embedded table definitions and data.
// Output: twelve numbered SQL results in tabular form.
#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/resultset_metadata.h>
#include <cppconn/exception.h>
using namespace std;
class Assignment7 {
    // ChatGPT: own the connection and statement for the entire run.
    unique_ptr<sql::Connection> con;
    unique_ptr<sql::Statement> stmt;
public:
    Assignment7(const string& user, const string& pass) {
        con.reset(sql::mysql::get_mysql_driver_instance()->connect("tcp://mysql.eecs.ku.edu:3306",user,pass));
        con->setSchema(user); // KU database name matches username.
        stmt.reset(con->createStatement());
    }
    void setup() {
        // ChatGPT: rebuild only assignment-specific tables using supplied SQL.
        stmt->execute("Drop TABLE IF EXISTS Student7");
        stmt->execute("CREATE TABLE Student7 (StdNo CHAR(11), StdFirstName VARCHAR(50), StdLastName VARCHAR(50), StdCity VARCHAR(50), StdState CHAR(2), StdZip CHAR(10), StdMajor CHAR(6), StdClass\tCHAR(6), StdGPA\tDECIMAL(3,2) DEFAULT 0,\tPRIMARY KEY (StdNo))");
        // ChatGPT revision: batch original seed rows to reduce server round trips.
        stmt->execute("INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES "
            "('123-45-6789', 'HOMER', 'WELLS', 'SEATTLE', 'WA', 'IS', 'FR', 3.00, '98121-1111'),"
            "('124-56-7890', 'BOB', 'NORBERT', 'BOTHELL', 'WA', 'FIN', 'JR', 2.70, '98011-2121'),"
            "('234-56-7890', 'CANDY', 'KENDALL', 'TACOMA', 'WA', 'ACCT', 'JR', 3.50, '99042-3321'),"
            "('345-67-8901', 'WALLY', 'KENDALL', 'SEATTLE', 'WA', 'IS', 'SR', 2.80, '98123-1141'),"
            "('456-78-9012', 'JOE', 'ESTRADA', 'SEATTLE', 'WA', 'FIN', 'SR', 3.20, '98121-2333'),"
            "('567-89-0123', 'MARIAH', 'DODGE', 'SEATTLE', 'WA', 'IS', 'JR', 3.60, '98114-0021'),"
            "('678-90-1234', 'TESS', 'DODGE', 'REDMOND', 'WA', 'ACCT', 'SO', 3.30, '98116-2344'),"
            "('789-01-2345', 'ROBERTO', 'MORALES', 'SEATTLE', 'WA', 'FIN', 'JR', 2.50, '98121-2212'),"
            "('876-54-3210', 'CRISTOPHER', 'COLAN', 'SEATTLE', 'WA', 'IS', 'SR', 4.00, '98114-1332'),"
            "('890-12-3456', 'LUKE', 'BRAZZI', 'SEATTLE', 'WA', 'IS', 'SR', 2.20, '98116-0021'),"
            "('901-23-4567', 'WILLIAM', 'PILGRIM', 'BOTHELL', 'WA', 'IS', 'SO', 3.80, '98113-1885')");
        stmt->execute("Drop table if exists Faculty7");
        stmt->execute("CREATE TABLE Faculty7 (FacNo\tCHAR(11), FacFirstName VARCHAR(30), FacLastName\tVARCHAR(30), FacCity VARCHAR(30),FacState CHAR(2), FacDept CHAR(10), FacRank CHAR(4), FacSalary\tDECIMAL(10,2), FacSupervisor CHAR(11), FacHireDate\tDATE, FacZipCode CHAR(10), PRIMARY KEY (FacNo))");
        // ChatGPT revision: batch original seed rows to reduce server round trips.
        stmt->execute("INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES "
            "('543-21-0987', 'VICTORIA', 'EMMANUEL', 'BOTHELL', 'WA', 'MS','PROF', 120000.0, NULL, '2008-04-15', '98011-2242'),"
            "('765-43-2109', 'NICKI', 'MACON', 'BELLEVUE', 'WA', 'FIN', 'PROF', 65000.00, NULL, '2009-04-11', '98015-9945'),"
            "('654-32-1098', 'LEONARD', 'FIBON', 'SEATTLE', 'WA', 'MS', 'ASSC', 70000.00, '543-21-0987', '2006-05-01', '98121-0094'),"
            "('098-76-5432', 'LEONARD', 'VINCE', 'SEATTLE', 'WA', 'MS', 'ASST', 35000.00, '654-32-1098', '2007-04-10', '98111-9921'),"
            "('876-54-3210', 'CRISTOPHER', 'COLAN', 'SEATTLE', 'WA', 'MS', 'ASST', 40000.00, '654-32-1098', '2011-03-01', '98114-1332'),"
            "('987-65-4321', 'JULIA', 'MILLS', 'SEATTLE', 'WA', 'FIN', 'ASSC', 75000.00, '765-43-2109', '2012-03-15', '98114-9954')");
        stmt->execute("Drop table if exists Course7");
        stmt->execute("CREATE TABLE Course7 (CourseNo CHAR(6), CrsDesc VARCHAR(50), CrsUnits INTEGER, PRIMARY KEY (CourseNo))");
        // ChatGPT revision: batch original seed rows to reduce server round trips.
        stmt->execute("INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES "
            "('FIN300', 'FUNDAMENTALS OF FINANCE', 4),"
            "('FIN450', 'PRINCIPLES OF INVESTMENTS', 4),"
            "('FIN480', 'CORPORATE FINANCE', 4),"
            "('IS320', 'FUNDAMENTALS OF BUSINESS PROGRAMMING', 4),"
            "('IS460', 'SYSTEMS ANALYSIS', 4),"
            "('IS470', 'BUSINESS DATA COMMUNICATIONS', 4),"
            "('IS480', 'FUNDAMENTALS OF DATABASE MANAGEMENT', 4)");
        stmt->execute("Drop table if exists Offering7");
        stmt->execute("CREATE TABLE Offering7 (OfferNo INTEGER, CourseNo CHAR(6), OffTerm CHAR(6), OffYear INTEGER, OffLocation VARCHAR(30), OffTime VARCHAR(10), FacNo CHAR(11), OffDays CHAR(6) DEFAULT 'MW', PRIMARY KEY (OfferNo))");
        // ChatGPT revision: batch original seed rows to reduce server round trips.
        stmt->execute("INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES "
            "(1111, 'IS320', 'SUMMER', 2020, 'BLM302', '10:30:00', NULL, 'MW'),"
            "(1234, 'IS320', 'FALL', 2019, 'BLM302', '10:30:00', '098-76-5432', 'MW'),"
            "(2222, 'IS460', 'SUMMER', 2019, 'BLM412', '13:30:00', NULL, 'TTH'),"
            "(3333, 'IS320', 'SPRING', 2020, 'BLM214', '08:30:00', '098-76-5432', 'MW'),"
            "(4321, 'IS320', 'FALL', 2019, 'BLM214', '15:30:00', '098-76-5432', 'TTH'),"
            "(4444, 'IS320', 'WINTER', 2020, 'BLM302', '15:30:00', '543-21-0987', 'TTH'),"
            "(5555, 'FIN300', 'WINTER', 2020, 'BLM207', '08:30:00', '765-43-2109', 'MW'),"
            "(5678, 'IS480', 'WINTER', 2020, 'BLM302', '10:30:00', '987-65-4321', 'MW'),"
            "(5679, 'IS480', 'SPRING', 2020, 'BLM412', '15:30:00', '876-54-3210', 'TTH'),"
            "(6666, 'FIN450', 'WINTER', 2020, 'BLM212', '10:30:00', '987-65-4321', 'TTH'),"
            "(7777, 'FIN480', 'SPRING', 2020, 'BLM305', '13:30:00', '765-43-2109', 'MW'),"
            "(8888, 'IS320', 'SUMMER', 2020, 'BLM405', '13:30:00', '654-32-1098', 'MW'),"
            "(9876, 'IS460', 'SPRING', 2020, 'BLM307', '13:30:00', '654-32-1098', 'TTH')");
        stmt->execute("Drop table if exists Enrollment7");
        stmt->execute("CREATE TABLE Enrollment7 (OfferNo INTEGER, StdNo CHAR(11), EnrGrade DECIMAL(3,2), PRIMARY KEY (OfferNo, StdNo))");
        // ChatGPT revision: batch original seed rows to reduce server round trips.
        stmt->execute("INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES "
            "(1234, '123-45-6789', 3.30),"
            "(1234, '234-56-7890', 3.50),"
            "(1234, '345-67-8901', 3.20),"
            "(1234, '456-78-9012', 3.10),"
            "(1234, '567-89-0123', 3.80),"
            "(1234, '678-90-1234', 3.40),"
            "(4321, '123-45-6789', 3.50),"
            "(4321, '124-56-7890', 3.20),"
            "(4321, '789-01-2345', 3.50),"
            "(4321, '876-54-3210', 3.10),"
            "(4321, '890-12-3456', 3.40),"
            "(4321, '901-23-4567', 3.10),"
            "(5555, '123-45-6789', 3.20),"
            "(5555, '124-56-7890', 2.70),"
            "(5678, '123-45-6789', 3.20),"
            "(5678, '234-56-7890', 2.80),"
            "(5678, '345-67-8901', 3.30),"
            "(5678, '456-78-9012', 3.40),"
            "(5678, '567-89-0123', 2.60),"
            "(5679, '123-45-6789', 2.00),"
            "(5679, '124-56-7890', 3.70),"
            "(5679, '678-90-1234', 3.30),"
            "(5679, '789-01-2345', 3.80),"
            "(5679, '890-12-3456', 2.90),"
            "(5679, '901-23-4567', 3.10),"
            "(6666, '234-56-7890', 3.10),"
            "(6666, '567-89-0123', 3.60),"
            "(7777, '876-54-3210', 3.40),"
            "(7777, '890-12-3456', 3.70),"
            "(7777, '901-23-4567', 3.40),"
            "(9876, '124-56-7890', 3.50),"
            "(9876, '234-56-7890', 3.20),"
            "(9876, '345-67-8901', 3.20),"
            "(9876, '456-78-9012', 3.40),"
            "(9876, '567-89-0123', 2.60),"
            "(9876, '678-90-1234', 3.30),"
            "(9876, '901-23-4567', 4.00),"
            "(1111, '901-23-4567', 0.00)");
    }
    void show(int n,const string& description,const string& query) {
        // ChatGPT: print column labels and rows using result metadata.
        cout << "\n" << n << ". " << description << "\n";
        unique_ptr<sql::ResultSet> r(stmt->executeQuery(query));
        auto* m=r->getMetaData();
        unsigned cols=m->getColumnCount();
        for(unsigned i=1;i<=cols;++i) cout << left << setw(24) << m->getColumnLabel(i).asStdString();
        cout << '\n';
        while(r->next()) {
            for(unsigned i=1;i<=cols;++i) cout << left << setw(24) << (r->isNull(i)?string("NULL"):r->getString(i).asStdString());
            cout << '\n';
        }
    }
    void run() {
        // ChatGPT: execute queries in assignment order; mutations precede displays.
        show(1,"Retrieve all student information for IS majors.","SELECT * FROM Student7 WHERE StdMajor='IS'");
        show(2,"Retrieve student numbers enrolled in more than two courses.","SELECT StdNo FROM Enrollment7 GROUP BY StdNo HAVING COUNT(*)>2");
        show(3,"List faculty hired in 2010 or earlier.","SELECT FacFirstName, FacLastName FROM Faculty7 WHERE FacHireDate < '2011-01-01'");
        show(4,"Retrieve course numbers offered in Summer 2020.","SELECT DISTINCT CourseNo FROM Offering7 WHERE OffTerm='SUMMER' AND OffYear=2020");
        show(5,"List faculty living in ZIP code 98114.","SELECT FacFirstName, FacLastName FROM Faculty7 WHERE FacZipCode LIKE '98114%'");
        show(6,"Retrieve the second-highest GPA.","SELECT MAX(StdGPA) AS SecondHighestGPA FROM Student7 WHERE StdGPA < (SELECT MAX(StdGPA) FROM Student7)");
        show(7,"Retrieve names appearing in both Student and Faculty.","SELECT DISTINCT s.StdFirstName,s.StdLastName FROM Student7 s JOIN Faculty7 f ON s.StdNo=f.FacNo AND s.StdFirstName=f.FacFirstName AND s.StdLastName=f.FacLastName");
        show(8,"Retrieve student numbers, names and number of selected courses.","SELECT s.StdNo,s.StdFirstName,s.StdLastName,COUNT(e.OfferNo) AS CourseCount FROM Student7 s LEFT JOIN Enrollment7 e ON s.StdNo=e.StdNo GROUP BY s.StdNo,s.StdFirstName,s.StdLastName");
        show(9,"Retrieve names and salaries of the three highest-paid faculty.","SELECT FacFirstName,FacLastName,FacSalary FROM Faculty7 ORDER BY FacSalary DESC,FacNo LIMIT 3");
        stmt->executeUpdate("INSERT INTO Student7 (StdNo,StdFirstName,StdLastName,StdCity,StdState,StdMajor,StdClass,StdGPA,StdZip) VALUES ('888-88-8888','ALICE','SMITH','TOPEKA','KS','CS','JR',3.85,'66610-1234')");
        show(10,"Insert junior CS student ALICE SMITH and display Student.","SELECT * FROM Student7");
        show(11,"Retrieve students without enrollment records.","SELECT s.* FROM Student7 s WHERE NOT EXISTS (SELECT 1 FROM Enrollment7 e WHERE e.StdNo=s.StdNo)");
        stmt->executeUpdate("UPDATE Student7 SET StdCity='OVERLAND PARK',StdState='KS',StdZip='66212' WHERE StdFirstName='BOB' AND StdLastName='NORBERT'"); // Assumed ZIP; prompt does not specify.
        show(12,"Update BOB NORBERT to Overland Park, KS and display Student.","SELECT * FROM Student7");
    }
};
int main() {
    // ChatGPT: collect credentials at runtime, never store them in source.
    string user,pass;
    cout << "MySQL username: "; getline(cin,user);
    cout << "MySQL password: "; getline(cin,pass);
    try { Assignment7 app(user,pass); app.setup(); app.run(); }
    catch(const sql::SQLException& e) { cerr << e.what() << '\n'; return 1; }
    catch(const std::exception& e) { cerr << e.what() << '\n'; return 1; } // Report other runtime failures.
    return 0;
}
