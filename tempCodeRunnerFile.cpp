#include <iostream>
#include "header.hpp"
#include <vector>
#include<ctime>
#include<map>
#include<sstream>
using namespace std;


TreeNode::TreeNode(){
   
        version_id=0;
        content="";
        message="";
        created_timestamp = time(0);
        snapshot_timestamp=-1;
        parent = nullptr;
}
TreeNode::TreeNode(int given_versionid, string cont, string msg, TreeNode* par) {
        version_id = given_versionid;
        content = cont;
        message = msg;
        created_timestamp = time(0);   // current time
        snapshot_timestamp = -1;        // default = not a snapshot
        parent = par;}
TreeNode::TreeNode(string cnt,string ms){
        version_id=0;
        content = cnt;
        message = ms;
        created_timestamp= time(0);
        snapshot_timestamp = -1; 
        parent = nullptr; 

    }

file::file(){
        root = new TreeNode();
        active_version= root;
        total_versions= 1;
        version_map[0]= root;
    }
file::file(string cnt,string mssg){
        root = new TreeNode(cnt,mssg);
        active_version= root;
        total_versions= 1;
        version_map[0]= root;
    }


unordered_map<string,file*> allfiles;
void createfile(string filename){
    file* new_file_pointer = new file();
    allfiles[filename]= new_file_pointer;
    //root is not initialized hence set to nullptr
    new_file_pointer->root->message = "version 0 has been snapshotted";
    new_file_pointer->root->snapshot_timestamp=time(nullptr);


}
bool issnapshot(TreeNode* node){
    return (node->snapshot_timestamp!=-1);
    
}
void insertdata(string filename,string contentnew){
    //pointer to the file class object corresponding to the respective filename.
    file* filepointer= allfiles[filename];
    //creating the pointer to the node of the active verion of file.
    TreeNode* curr_version= allfiles[filename]->active_version;
    if (issnapshot(curr_version)){
        //pointer to the current version;
        //TreeNode* curr_version= allfiles[filename]->active_version;
        int current_versionID = curr_version->version_id;
        vector<TreeNode*>& children_vector = curr_version->children;
        //create new version of file using the constructor which takes in content as argument.
        // this constructor just puts the content in place and adds the created time. version is 0, parent is not set, snapshot is set to -1, mssg is empty, so deal with all of this now.
        TreeNode* child = new TreeNode(contentnew);
        child->version_id=current_versionID+1;
        child->parent = curr_version;
        allfiles[filename]->active_version=child;
        children_vector.push_back(child);
        (filepointer->total_versions)++;
        
        
    }
    else{
        curr_version->content+=contentnew;
    }
}
void snapshot(string filename,string messagenew){
    TreeNode* curr_version= allfiles[filename]->active_version;
    curr_version->snapshot_timestamp=time(nullptr);
    curr_version->message=messagenew;
}
void readfile(string filename){
    TreeNode* curr_version= allfiles[filename]->active_version;
    string curr_version_content = curr_version->content;
    cout<<curr_version_content;
    cout<<endl;
}
void updatedata(string filename,string contentnew){
    file* filepointer= allfiles[filename];
    TreeNode* curr_version= allfiles[filename]->active_version;
    if (issnapshot(curr_version)){
        //pointer to the current version;
        //TreeNode* curr_version= allfiles[filename]->active_version;
        int current_versionID = curr_version->version_id;
        
        vector<TreeNode*>& children_vector = curr_version->children;
        //pass by reference as i want to modify this vector itself.
        
        TreeNode* child = new TreeNode(contentnew);
        child->version_id=current_versionID+1;
        child->parent = curr_version;
        allfiles[filename]->active_version=child;
        balak.push_back(child);
        filepointer->total_versions++;
        
    }
    else{
        curr_version->content=contentnew;
    }
}


int main()
{

createfile("DASSI");
readfile("DASSI");
TreeNode* curr_version= allfiles["DASSI"]->active_version;
cout<<"pointer to curr verison"<<curr_version<<endl;
cout<<"create time stamp"<<curr_version->created_timestamp<<endl;
cout<<"snapshot time stamp"<<curr_version->snapshot_timestamp<<endl;
cout<<endl<<endl;
//active pointer not being updated. why?

insertdata("DASSI","LOLOLOLOL");
//new version created- i believe new create timestamp and null for snapshot
TreeNode* curr_version1= allfiles["DASSI"]->active_version;
cout<<"pointer to curr verison"<<curr_version1<<endl;
cout<<"create time stamp"<<curr_version1->created_timestamp<<endl;
cout<<"snapshot time stamp"<<curr_version1->snapshot_timestamp<<endl;
cout<<endl<<endl;












    
    return 0;
}

    
    
