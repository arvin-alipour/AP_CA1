#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include<sstream>
using namespace std;
void add_task(string &tname, int prioriti);
void add_employee(string &employeename);
void assign_employee(string &task_name, string &employee_name);
void finish_task(string &task_name);
void report_all();
bool compare_tasks(const pair<string, int> &a, const pair<string, int> &b);
void report_ongoing();
void report_employee(string &employee);
map<string, string> task_situation;
vector<string> task_name;
vector<int> priority;
vector<string> kolledasturat;
int main()
{
  string command;
  string word;
  while (getline(cin,command)){
    if(command.empty()){
      break;
    }
    kolledasturat.push_back(command);
  }
  for(const string& command:kolledasturat)
  {
    istringstream iss(command);
    vector<string> words;
    while(iss >> word){
      words.push_back(word);
    }
    if(words.empty()){
      continue;;
    }
    if (words[0] == "add_task"&&words.size()==3)
    {
      string task_name=words[1];
      int priority;
      stringstream ss(words[2]);
      ss >> priority;
      add_task(task_name, priority);
    }
    else if (words[0] == "add_employee" &&words.size()==2)
    {
      string empname=words[1];
      add_employee(words[1]);
    }
    else if (words[0] == "assign_employee" &&words.size()==3)
    {
      string empname=words[2], task_name=words[1];
      assign_employee(words[1], words[2]);
    }
    else if (words[0] == "finish_task" &&words.size()==2)
    {
      string task_name=words[1];
      finish_task(words[1]);
    }
    else if (words[0] == "report" && words[1]== "all"&&words.size()==2)
    {
      report_all();
    }
    else if (words[0] == "report" && words[1]== "ongoing" &&words.size()==2)
    {
      report_ongoing();
    }
    else if (words[0] == "report" && words[1]== "employee" &&words.size()==3)
    {
      string empname=words[2];
      report_employee(words[2]);
    }
  }
  return 0;
}

void add_task(string &tname, int prioriti)
{
  task_name.push_back(tname);
  priority.push_back(prioriti);
  task_situation[tname] = "TODO";
  cout << "add_task " << tname << " " << prioriti << endl;
}
vector<string> employee_name;
void add_employee(string &employeename)
{
  employee_name.push_back(employeename);
  cout << "add_employee " << employeename << endl;
}

map<string, vector<string>> task_assignments;
void assign_employee(string &task_name, string &employee_name)
{
  if (task_situation[task_name] == "TODO"|| task_situation[task_name] == "ONGOING")
  {
    task_assignments[task_name].push_back(employee_name);
    task_situation[task_name] = "ONGOING";
    cout << "assign_employee " << task_name << " " << employee_name << endl;
  }
}

void finish_task(string &task_name)
{
  if (task_situation[task_name] == "ONGOING")
  {
    task_situation[task_name] = "DONE";
    cout << "finish_task " << task_name << endl;
  }
}

void report_all()
{
  int number_of_todo_tasks = 0, number_of_ongoing_tasks = 0, number_of_done_tasks = 0;
  for (auto it = task_situation.begin(); it != task_situation.end(); ++it)
  {
    if (it->second == "TODO")
    {
      number_of_todo_tasks++;
    }
    else if (it->second == "ONGOING")
    {
      number_of_ongoing_tasks++;
    }
    else if (it->second == "DONE")
    {
      number_of_done_tasks++;
    }
  }
  cout << "TODO: " << number_of_todo_tasks << endl;
  cout << "ONGOING: " << number_of_ongoing_tasks << endl;
  cout << "DONE: " << number_of_done_tasks << endl;
}

bool compare_tasks(const pair<string, int> &a, const pair<string, int> &b)
{
  if (a.second == b.second)
  {
    return a.first < b.first;
  }
  else
  {
    return a.second < b.second;
  }
}

bool compare_employeestask(const string&a,const string&b){
    return find(task_name.begin(),task_name.end(),a)<find(task_name.begin(),task_name.end(),b);
}

void report_ongoing()
{
  vector<pair<string, int>> ongoinng_tasks;
  for (int i = 0; i < task_name.size(); i++)
  {
    if (task_situation[task_name[i]] == "ONGOING")
    {
      ongoinng_tasks.push_back({task_name[i], priority[i]});
    }
  }
  sort(ongoinng_tasks.begin(), ongoinng_tasks.end(), compare_tasks);
  
  
  for (const auto &task : ongoinng_tasks)
  {
    cout << task.first << "(" << task.second << "):";
    vector<string> employees=task_assignments[task.first];
    sort(employees.begin(), employees.end());
    for (int j = 0; j < employees.size(); j++)
    {
      cout <<employees[j];
      if (j < employees.size() - 1)
        cout << ", ";
    }
    cout << endl;
  }
}

void report_employee(string &employee)
{
  vector<string> ongoing_tasks;
  int donetask = 0;
  for (const auto &task : task_assignments)
  {
    if (task_situation[task.first] == "DONE")
    {
      auto it=find(task.second.begin(), task.second.end(), employee);
      if(it!= task.second.end())
      {
        donetask++;
      }
    }
    else if (task_situation[task.first] == "ONGOING")
    {
      auto it=find(task.second.begin(), task.second.end(), employee);
      if(it!= task.second.end())
      {
        ongoing_tasks.push_back(task.first);
      }
    }
  }
  sort(ongoing_tasks.begin(),ongoing_tasks.end(),compare_employeestask);
  cout << employee << " "<<"has done "<< donetask <<" "<< "tasks." << endl;
  if (!ongoing_tasks.empty())
  {
    cout << employee << " is currently working on these tasks:" << endl;
    for (int i = 0; i < ongoing_tasks.size(); i++)
    {
      cout << i + 1 << ". " << ongoing_tasks[i] << endl;
    }
  }
  else
  {
    cout << employee << " is currently not working on any tasks."<<endl;
  }
}
