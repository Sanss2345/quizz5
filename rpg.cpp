#include <iostream> 
#include <string> 
#include <vector>


using namespace std; 
struct Espada {    
    string nombre;   // public por defecto   
    int    dano; 
};  // <-- quita este ';' y mira el error del compilador

//BLOQUE 1
class Personaje { 
    public:    // Constructor con lista de inicializacion 
    virtual void atacar() const {        
        cout << nombre_ << " ataca de forma basica." << endl;    
    }   
        Personaje(string nombre, int vida, int nivel)        
        : nombre_(nombre),   // asigna el parametro 'nombre' al atributo nombre_          
        vida_(vida),          
        nivel_(nivel)  {}    
    void mostrar() const {   // const: este metodo no modifica el objeto        
        cout << "[" << nivel_ << "] " << nombre_<< "  HP: " << vida_ << endl;    
    }    
    // Getters: acceso de lectura a atributos protegidos    
    string getNombre() const { return nombre_; }    
    int    getVida()   const { return vida_;   }    
    int    getNivel()  const { return nivel_;  }    
    // Destructor -- lo convertiremos en virtual en el Bloque 4    
    virtual ~Personaje() {} protected:   
    // accesible desde esta clase Y desde sus clases hijas (Bloque 2)    
        string nombre_;    
        int    vida_;    
        int    nivel_; 
};   // <-- punto y coma obligatorio


//BLOQUE 2
class Guerrero : public Personaje {   // hereda de Personaje 
    public:    
    Guerrero(string nombre, int vida, int nivel,             
        string arma, int fuerza)        
        : Personaje(nombre, vida, nivel),   // inicializa la parte Personaje primero          
        arma_(arma),          
        fuerza_(fuerza) {}    
        void info_guerrero() const {        
            cout << "  Arma  : " << arma_ << endl;        
            cout << "  Fuerza: " << fuerza_<< endl;    
        } 
        void atacar() const override {        
            cout << nombre_ << " golpea con " <<arma_ << endl;        
            cout << "  Dano fisico: " << fuerza_ * 2 << endl;    
        }
        private:    
        string arma_;    
        int    fuerza_; 
};

class Mago : public Personaje { 
    public:    
    Mago(string nombre, int vida, int nivel,         
        string escuela, int mana)        
        : Personaje(nombre, vida, nivel),   // inicializa la parte Personaje          
        escuela_(escuela),          
        mana_(mana)  {}    
        void info_mago() const {        
            cout << "  Escuela: " << escuela_ << endl;        
            cout << "  Mana   : " << mana_ << endl;    
        } 
        void atacar() const override {        
            cout << nombre_ << " lanza hechizo de" <<escuela_ << endl;        
            cout << "  Dano magico : " << mana_/2 << endl;    
        }
        private:    
        string escuela_;    
        int    mana_; 
};

//Clase Arquero agregada.
class Arquero : public Personaje{
    public:
    Arquero(string nombre, int vida, int nivel, string arco, int precision) 
        : Personaje(nombre,vida,nivel),
        arco_(arco),
        precision_(precision){}
    void atacar() const override{
        cout<< nombre_<<" dispara con: "<<arco_<<endl;
        cout<<"Precision: "<< precision_ <<endl<<"% Dano: "<< precision_*3 <<endl;
    }
    private:
    string arco_;
    int precision_;
};






int main() {  
    //BLOQUE 0  
    Espada e;    
    e.nombre = "Hacha";    
    e.dano   = 42;    
    cout << e.nombre << " -- dano: " << e.dano << endl;     


    //BLOQUE 1
    Personaje p("Thorin", 100, 5);    
    p.mostrar();  
    
    Personaje p2("Elara", 85, 3);
    p2.mostrar();
 


    //BLOQUE 2
    Guerrero g("Thorin", 100, 5, "Hacha de Guerra", 42);    
    g.mostrar();        // HEREDADO de Personaje -- no lo escribiste en Guerrero    
    g.info_guerrero();  // PROPIO de Guerrero    
    cout << endl;    
    Mago m("Elara", 75, 7, "Fuego", 120);    
    m.mostrar();        // HEREDADO de Personaje    
    m.info_mago();      // PROPIO de Mago    
    
    //Guerrero extra
    Guerrero g2("Ragnar", 120, 8 , "Runa", 58);
    g2.mostrar();
    g2.info_guerrero();
    cout<<endl;
    //Mago extra
    Mago m2("Seraphina", 60, 9, "Mana", 200);    
    m2.mostrar();          
    m2.info_mago();     

    //bloque 3
    Personaje p3("Aldeano", 30, 1);    
    Guerrero  g3("Thorin",  100, 5, "Hacha de Guerra", 42);    
    p3.atacar();   // version base del padre 
    cout<< endl;   
    g3.atacar();   // override de Guerrero        

    Mago m3("Elara", 75, 7, "Fuego", 120);
    m3.atacar();


    //bloque 4
    vector<Personaje*> partida;    
    partida.push_back(new Personaje("Aldeano",30,1));  // Personaje: "Aldeano", 30, 1    
    partida.push_back(new Guerrero("Thorin", 100, 5, "Hacha de Guerra", 42));  // Guerrero: "Thorin", 100, 5, "Hacha de Guerra", 42    
    partida.push_back(new Mago("Elara", 75, 7, "Fuego", 120));  // Mago: "Elara", 75, 7, "Fuego", 120    
    partida.push_back(new Guerrero("Ragnar", 120, 8, "Espada Runa", 58));  // Guerrero: "Ragnar", 120, 8, "Espada Runa", 58
    //Agrego arqueros
    partida.push_back(new Arquero("Robin Hood", 100, 3, "arco", 75));
    partida.push_back(new Arquero("Artemisa", 100, 7, "Arco", 90));

    cout << "=== RONDA DE COMBATE ===" << endl;    
    for (Personaje* p : partida) {        
        p->mostrar();   // dispatch virtual -- ejecuta mostrar() de Personaje        
        p->atacar();    // dispatch virtual -- cada objeto responde a su manera        
        cout << endl;    
    }    // Liberar memoria: delete activa el destructor virtual correcto    
    for (Personaje* p : partida) delete p;    


}



