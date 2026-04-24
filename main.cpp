#include <iostream>
#include <locale.h>
#include <fstream>
#include <vector>
#include <sstream>
#include <limits>

using namespace std;

// ================= ESTRUCTURA =================
struct Estudiante{
    string nombre, carrera, carnet, curso, sede, sexo, seccion;
    int edad;
};

// ================= FUNCIONES VISUALES =================

void gotoxy(int x,int y){
    cout << "\033[" << y << ";" << x << "H";
}

// ✅ CORREGIDO
void pausa(){
    cout<<"\nPresione ENTER para continuar...";
    cin.get();
}

void ventana(int x1,int y1,int x2,int y2){
    for(int i=x1;i<=x2;i++){
        gotoxy(i,y1); cout<<"─";
        gotoxy(i,y2); cout<<"─";
    }
    for(int i=y1;i<=y2;i++){
        gotoxy(x1,i); cout<<"│";
        gotoxy(x2,i); cout<<"│";
    }
    gotoxy(x1,y1); cout<<"┌";
    gotoxy(x2,y1); cout<<"┐";
    gotoxy(x1,y2); cout<<"└";
    gotoxy(x2,y2); cout<<"┘";
}

// ================= ARCHIVOS =================

void guardarArchivo(vector<Estudiante> lista){
    ofstream archivo("RegistroEstudiantes.txt");
    for(auto e: lista){
        archivo << e.nombre<<"|"<<e.carrera<<"|"<<e.carnet<<"|"<<e.curso<<"|"<<e.sede<<"|"<<e.sexo<<"|"<<e.seccion<<"|"<<e.edad<<endl;
    }
}

vector<Estudiante> cargarArchivo(){
    vector<Estudiante> lista;
    ifstream archivo("RegistroEstudiantes.txt");
    string linea;

    while(getline(archivo,linea)){
        stringstream ss(linea);
        Estudiante e;
        string edadStr;

        getline(ss,e.nombre,'|');
        getline(ss,e.carrera,'|');
        getline(ss,e.carnet,'|');
        getline(ss,e.curso,'|');
        getline(ss,e.sede,'|');
        getline(ss,e.sexo,'|');
        getline(ss,e.seccion,'|');
        getline(ss,edadStr,'|');

        try{
            e.edad = stoi(edadStr);
        }catch(...){
            e.edad = 0;
        }

        lista.push_back(e);
    }

    return lista;
}

// ================= FUNCIONES =================

bool carnetExiste(const vector<Estudiante>& lista, string carnet){
    for(auto e: lista){
        if(e.carnet == carnet){
            return true;
        }
    }
    return false;
}

void consultarListado(){
    vector<Estudiante> lista = cargarArchivo();

    system("clear");
    cout<<"\n=== LISTADO DE REGISTROS ===\n";

    if(lista.empty()){
        cout<<"No hay registros.\n";
        pausa();
        return;
    }

    for(int i=0;i<lista.size();i++){
        cout<<"["<<i+1<<"] "
            <<lista[i].nombre<<" | "
            <<lista[i].carnet<<" | "
            <<lista[i].carrera<<endl;
    }
}

void vaciarRegistros(){
    char confirmacion;

    system("clear");
    cout<<"Esta accion eliminara TODOS los registros\n";
    cout<<"Desea continuar? (S/N): ";
    cin>>confirmacion;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ✅ clave

    if(confirmacion=='S' || confirmacion=='s'){
        ofstream archivo("RegistroEstudiantes.txt");
        cout<<"Todos los registros fueron eliminados\n";
    }else{
        cout<<"Operacion cancelada\n";
    }

    pausa();
}

void ingresoDatos(){
    vector<Estudiante> lista = cargarArchivo();
    Estudiante e;

    system("clear");
    ventana(10,3,75,22);

    // ❌ ELIMINADO el cin.ignore inicial (causaba el ENTER extra)

    do{
        gotoxy(15,10); cout<<"Seccion: ";
        getline(cin,e.seccion);
    }while(e.seccion.empty());

    do{
        gotoxy(15,12); cout<<"Nombre: ";
        getline(cin,e.nombre);
    }while(e.nombre.empty());

    do{
        gotoxy(15,13); cout<<"Carrera: ";
        getline(cin,e.carrera);
    }while(e.carrera.empty());

    do{
        gotoxy(15,14); cout<<"Sede: ";
        getline(cin,e.sede);
    }while(e.sede.empty());

    bool valido = false;

    do{
        gotoxy(15,15); cout<<"Carnet:            ";
        gotoxy(23,15);
        getline(cin,e.carnet);

        if(e.carnet.empty()){
            gotoxy(15,18); cout<<"Carnet vacio";
            continue;
        }

        if(carnetExiste(lista,e.carnet)){
            gotoxy(15,18); cout<<"Carnet ya existe";
        }else{
            gotoxy(15,18); cout<<"                ";
            valido = true;
        }

    }while(!valido);

    do{
        gotoxy(15,16); cout<<"Sexo: ";
        getline(cin,e.sexo);
    }while(e.sexo.empty());

    do{
        gotoxy(15,17); cout<<"Edad: ";
        cin>>e.edad;
    }while(e.edad<=0);

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ✅ necesario

    e.curso = "Programacion I";

    lista.push_back(e);
    guardarArchivo(lista);

    gotoxy(20,20); cout<<"Guardado correctamente";
    pausa();
}

void mostrarGenerales(){
    vector<Estudiante> lista = cargarArchivo();
    system("clear");

    cout<<"\n=== DATOS GENERALES ===\n";

    if(lista.empty()){
        cout<<"No hay registros.\n";
        pausa();
        return;
    }

    for(auto e: lista){
        cout<<"\nNombre: "<<e.nombre
            <<"\nEdad: "<<e.edad
            <<"\nSexo: "<<e.sexo
            <<"\nSede: "<<e.sede<<endl;
    }

    pausa();
}

void mostrarAcademicos(){
    vector<Estudiante> lista = cargarArchivo();
    system("clear");

    cout<<"\n=== DATOS ACADEMICOS ===\n";

    if(lista.empty()){
        cout<<"No hay registros.\n";
        pausa();
        return;
    }

    for(auto e: lista){
        cout<<"\nCarnet: "<<e.carnet
            <<"\nCarrera: "<<e.carrera
            <<"\nCurso: "<<e.curso
            <<"\nSeccion: "<<e.seccion<<endl;
    }

    pausa();
}

void consultar(){
    vector<Estudiante> lista = cargarArchivo();
    system("clear");

    cout<<"\n=== TODOS LOS REGISTROS ===\n";

    if(lista.empty()){
        cout<<"No hay registros.\n";
        pausa();
        return;
    }

    for(int i=0;i<lista.size();i++){
        cout<<"\n["<<i+1<<"] "<<lista[i].nombre<<" - "<<lista[i].carnet;
    }

    pausa();
}

void modificar(){
    vector<Estudiante> lista = cargarArchivo();

    system("clear");

    // ✅ Si no hay registros, salir inmediatamente
    if(lista.empty()){
        cout<<"No hay registros.\n";
        pausa();
        return;
    }

    consultarListado();

    int pos;

    cout<<"\nSeleccione numero a modificar: ";

    // ✅ Validación de entrada
    if(!(cin >> pos)){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Entrada invalida.\n";
        pausa();
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    pos--;

    if(pos>=0 && pos<lista.size()){
        cout<<"\n--- EDITANDO ---\n";

        cout<<"Nombre: "; getline(cin,lista[pos].nombre);
        cout<<"Carrera: "; getline(cin,lista[pos].carrera);
        cout<<"Sede: "; getline(cin,lista[pos].sede);
        cout<<"Sexo: "; getline(cin,lista[pos].sexo);
        cout<<"Seccion: "; getline(cin,lista[pos].seccion);
        cout<<"Edad: ";

        // ✅ Validar edad
        while(!(cin >> lista[pos].edad) || lista[pos].edad <= 0){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout<<"Edad invalida. Intente de nuevo: ";
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        guardarArchivo(lista);
        cout<<"Modificado correctamente\n";
    }else{
        cout<<"Opcion invalida\n";
    }

    pausa();
}

void eliminar(){
    vector<Estudiante> lista = cargarArchivo();

    system("clear");

    // ✅ Si no hay registros, salir inmediatamente
    if(lista.empty()){
        cout<<"No hay registros.\n";
        pausa();
        return;
    }

    consultarListado();

    int pos;
    char confirmacion;

    cout<<"\nSeleccione numero a eliminar: ";

    // ✅ Validación de entrada
    if(!(cin >> pos)){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Entrada invalida.\n";
        pausa();
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    pos--;

    if(pos>=0 && pos<lista.size()){
        cout<<"Eliminar a "<<lista[pos].nombre<<"? (S/N): ";

        cin>>confirmacion;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if(confirmacion=='S' || confirmacion=='s'){
            lista.erase(lista.begin()+pos);
            guardarArchivo(lista);
            cout<<"Eliminado\n";
        }else{
            cout<<"Cancelado\n";
        }
    }else{
        cout<<"Opcion invalida\n";
    }

    pausa();
}

void buscarPorCarnet(){
    vector<Estudiante> lista = cargarArchivo();
    string carnet;
    bool encontrado = false;

    system("clear");
    cout<<"Ingrese carnet: ";
    cin>>carnet;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ✅

    for(auto e: lista){
        if(e.carnet == carnet){
            cout<<"\nNombre: "<<e.nombre;
            cout<<"\nCarrera: "<<e.carrera;
            cout<<"\nEdad: "<<e.edad<<endl;
            encontrado = true;
            break;
        }
    }

    if(!encontrado)
        cout<<"No encontrado\n";

    pausa();
}

// ================= MAIN =================

int main(){
    setlocale(LC_ALL,"");

    int opcion;

    do{
        system("clear");
        ventana(10,3,75,22);

        gotoxy(25,5); cout<<"SISTEMA DE ESTUDIANTES";
        gotoxy(25,6); cout<<"Grupo 1";

        gotoxy(15,8); cout<<"1. Ingreso";
        gotoxy(15,9); cout<<"2. Generales";
        gotoxy(15,10); cout<<"3. Academicos";
        gotoxy(15,11); cout<<"4. Consulta";
        gotoxy(15,12); cout<<"5. Modificar";
        gotoxy(15,13); cout<<"6. Eliminar";
        gotoxy(15,14); cout<<"7. Buscar";
        gotoxy(15,15); cout<<"8. Vaciar";
        gotoxy(15,16); cout<<"9. Salir";

        gotoxy(15,18); cout<<"Opcion: ";
        cin>>opcion;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ✅ CLAVE

        switch(opcion){
            case 1: ingresoDatos(); break;
            case 2: mostrarGenerales(); break;
            case 3: mostrarAcademicos(); break;
            case 4: consultar(); break;
            case 5: modificar(); break;
            case 6: eliminar(); break;
            case 7: buscarPorCarnet(); break;
            case 8: vaciarRegistros(); break;
        }

    }while(opcion!=9);

    return 0;
}
