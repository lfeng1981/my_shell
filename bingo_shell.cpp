#include<iostream>
#include<string>
#include<cstdlib>
#include<limits.h>
#include<filesystem>
#include<cstring>
#ifdef _WIN32
#include<direct.h>
#else
#include<unistd.h>
#endif
using namespace std;
using namespace filesystem;
char original_dir[PATH_MAX];
int main() {
    getcwd(original_dir,
    sizeof(original_dir));
    string input;
    string cd="C:/";
    string username="default";
    string password="";
    cout<<"Welcome to Bingo shell!\n";
    cout<<"Bingo shell version 1.0.0\n";
    cout<<"Please enter your username:";
    cin>>username;
    cout<<"\nPlease enter your password:";
    cin>>password;
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif
    for(;;) {
        cout<<cd<<">";
        getline(cin,input);
        if(input.empty()) {
            continue;
        }
        if(input=="exit") {
            return 0;
        }
        if(input.size()>=3&&input.substr(0,3)=="cd ") {
            string cd_path=input.substr(3);
            if(!exists(cd_path)||!is_directory(cd_path)) {
                cout<<"cd: No such file or directory\n";
                continue;
            }
            if(cd_path.empty()) {
                cout<<"cd: missing directory argument\n";
                continue;
            }
            #ifdef _WIN32
            if(_chdir(cd_path.c_str())!=0)
            #else
            if(chdir(cd_path.c_str())!=0)
            #endif
            {
                cout<<"cd: Permission denied\n";
                continue;
            }
            cd=current_path().string();
            continue;
        }
        if(input=="help") {
            system((string(original_dir)+"/help").c_str());
            continue;
        }
        if(input=="whoami") {
            cout<<username<<"\n";
        }
        size_t first_name=input.find(' ');
        string cmd=input.substr(0,first_name);
        string cmd_full=string(original_dir)+"/"+cmd;
        if(!exists(cmd_full)) {
            cout<<cmd<<": command not found\n";
            continue;
        }
        system(input.c_str());
    }
    return 0;
}
