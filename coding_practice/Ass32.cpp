#include <iostream>
#include<memory>
using namespace std;

class Shader{
    string name;
    string type;

    public:
    

    Shader(string name, string type): name(name),type(type){
        cout<<"[Shader Compiled]"<<endl;
    }
  
    ~Shader(){
        cout<<"[Shader Destroyed]"<<endl;
    }

int getRefrenceCount(shared_ptr<Shader>& shader){
        return shader.use_count();
    }


};


int main(){
    
auto shader = make_shared<Shader>("main_vert", "vertex");
cout << "Ref count: " << shader.use_count() << endl; // 1
{
 auto rendererRef = shader;
 cout << "Ref count: " << shader.use_count() << endl; // 2
 auto editorRef = shader;
 cout << "Ref count: " << shader.use_count() << endl; // 3
}
cout << "Ref count: " << shader.use_count() << endl;


}