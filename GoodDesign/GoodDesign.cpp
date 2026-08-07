#include<iostream>
#include<string>
#include<vector>
#include<fstream>

using namespace std;

class DocumentElement {
public:
    virtual string render() = 0;
};

class TextElement: public DocumentElement {
private:
    string text;

public:
    TextElement(string text){
        this->text = text;
    }

    string render() override {
        return text;
    }
};

class ImageElement: public DocumentElement {
private:
    string imagePath;

public:
    ImageElement(string imagePath){
        this->imagePath = imagePath;
    }

    string render() override {
        return "[Image: " + imagePath + " ]";
    }
};

class NewLineElement: public DocumentElement {
public:
    string render() override {
        return "\n";
    }
};

class TabElement: public DocumentElement {
public:
    string render() override {
        return "\t";
    }
};

class Document {
private:
    vector<DocumentElement*> documenetElements;

public:
    void addElement(DocumentElement* element){
        documenetElements.push_back(element);
    }

    string render() {
        string result;
        for(auto element: documenetElements){
            result += element->render();
        }
        return result;
    }
};

class Persistance {
public:
    virtual void save(string data) = 0;
};

class FileStorage: public Persistance {
public:
    void save(string data) override {
        ofstream outFile("document.txt");
        if(outFile){
            outFile << data;
            outFile.close();
            cout << "Document saved to document.txt" << endl;
        } else {
            cout << "Error: Unable to open file for writing" << endl;
        }
    }
};

class DBStorage: public Persistance {
public:
    void save(string data) override {
        // save to DB
    }
};

class DocumentEditor {
private:
    Document* document;
    Persistance* storage;
    string renderedDocument;

public:
    DocumentEditor(Document* document, Persistance* storage){
        this->document = document;
        this->storage = storage;
    }

    void addText(string text){
        document->addElement(new TextElement(text));
    }

    void addImage(string imagePath){
        document->addElement(new ImageElement(imagePath));
    }

    void addNewLine(){
        document->addElement(new NewLineElement());
    }

    void addTabElement(){
        document->addElement(new TabElement());
    }

    string renderDocument(){
        if(renderedDocument.empty()){
            renderedDocument = document->render();
        }
        return renderedDocument;
    }

    void saveDocument(){

    }
};

int main() {
    Document* document = new Document();
    Persistance* persistance = new FileStorage();

    DocumentEditor* editor = new DocumentEditor(document, persistance);

    editor->addText("Hello, world!");
    editor->addNewLine();
    editor->addText("This is a real-world document editor example.");
    editor->addNewLine();
    editor->addTabElement();
    editor->addText("Indented text after a tab space.");
    editor->addNewLine();
    editor->addImage("picture.jpg");

    cout<< editor->renderDocument()<< endl;

    editor->saveDocument();

    return 0;
}
