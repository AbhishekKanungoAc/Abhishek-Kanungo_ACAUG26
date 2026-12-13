#include<iostream>
#include<memory>

using namespace std;

class Texture{
    string name;
    int width;
    int height;

public:

    // GETTER
    string getName() const {
        return this->name;
    }

    int getWidth() const {
        return this->width;
    }

    int getHeight() const{
        return this->height;
    }

    // SETTER

    void setName(const string& name){
        this->name = name;
    }

    void setWidth(int width) {
        this->width = width;
    }

    void setHeight(int height){
        this->height = height;
    }

    // CONSTRUCTOR

    Texture(string name , int width , int height) : name(name) , width(width) , height(height) {
        cout<< "Texture Loaded !" << endl;
    }

    //DESTRUCTOR
    ~Texture(){
        cout<< "Texture Released !" << endl;
    }

    void display() const {
        cout<< "Texture name : " << getName() << endl;
        cout<< "Texture height : " << getHeight()<< endl;
        cout<< "Texture width : " << getWidth()<< endl;
    }
};

class Shader{
    string name;
    string type;

    public:

    Shader(string name , string type) : name(name) , type(type) {
        cout<< "Shader Compiled" << endl ;
    }

    ~Shader(){
        cout<< "Shader Destroyed" << endl;
    }

    int getRefrenceCount(shared_ptr<Shader>& shader){
        return shader.use_count();
    }
};


class AudioClip{
    string name;
    double radius;

    public:

    //GETTERS
    string getName(){
        return this->name;
    }

    double getRadius(){
        return this->radius;
    }

    //SETTERS

    void setName(string name){
        this->name = name;
    }

    void setRadius(double radius){
        this->radius = radius;
    }

    AudioClip(string name , double radius) : name(name) , radius(radius){
        cout<< "Audio compiled !" << endl;
    }

    ~AudioClip(){
        cout<< "Audio released !" << endl;
    }
};




int main(){

    auto text1 = make_unique<Texture>("Sprite", 512 , 512);
    // unique_ptr<Texture> text1 = make_unique<Texture>();
    text1->display();

    unique_ptr<Texture> text2 = move(text1);

    cout<< "Text1 is null: " << ((text1 == nullptr) ? "Yes" : "No") << endl;


    shared_ptr<Shader> ptr1 = make_shared<Shader>("Main_Vert" , "vertex");
    // autp ptr1 = make_shared<Shader>();
    cout<<"Initial Count : "<< ptr1.use_count() << endl;

    {
        auto RenderRef = ptr1;
        cout<<"Count after RenderRef : "<< RenderRef.use_count() << endl;


        auto EditorRef = ptr1;
        cout<<"Count after RenderRef : "<< EditorRef.use_count() << endl;
    }

    cout<< "Count after curly braces : " << ptr1.use_count() << endl;



    shared_ptr<AudioClip> audio = make_shared<AudioClip>("Explosion",3.5);

    cout<< "Use Count : " << audio.use_count() << endl;
    weak_ptr<AudioClip> observer = audio;

    if(auto clip = observer.lock()){
        cout<< "Clip Alive : " << clip->getName() << endl;
    }
    audio.reset();

    if(observer.expired()){
        cout<<"Observer Expired" << endl;
    }
}