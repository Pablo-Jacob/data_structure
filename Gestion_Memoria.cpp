#include <iostream>
#include <fstream>
#include <queue>
#include <list>
#include <string>
#include <vector>
using namespace std;

const string nombreArchivo = "estructuras.txt";
const int ORDEN = 2;  //Grado mínimo del árbol B (t=2)

struct NodoListaPila {
	int numero;
	NodoListaPila *sig;
		
	NodoListaPila(int &valor) {
		numero = valor;
		sig = NULL;
	}
};

struct NodoBinarioAVL {
	int numero;
	NodoBinarioAVL *izq;
	NodoBinarioAVL *der;
	int altura;
	
	NodoBinarioAVL(int &valor) {
		numero = valor;
		izq = der = NULL;
		altura = 1;
	}
};

struct NodoB {
	int claves[2 * ORDEN - 1];
	NodoB *hijos[2 * ORDEN];
	int numClaves;
	bool esHoja;
	
	NodoB() {
		numClaves = 0;
		esHoja = true;
		
		for(int i=0;i<2 * ORDEN;i++) {
			hijos[i] = NULL;
		}
	}
};

struct MemoryBlock {
	int id;
    int size;
    bool allocated;
    
	MemoryBlock(int _id, int _size) {
		id = _id;
		size = _size;
		allocated = false;
	}
};

class EstructuraDatosListaHash {
	public:
		virtual void insertar(int &valor) = 0;
		virtual void eliminar(int &valor) = 0;
    	virtual void mostrar() = 0;
    	virtual void guardarEnArchivo() = 0;
    	virtual string nombre() const = 0;
    	virtual ~EstructuraDatosListaHash() {}
};

class AsignacionMemoria {
	protected:
		vector<MemoryBlock> memory;
		int processId;
		int numProcesos;
		int size;
		
	public:
		virtual void insertar(int &processSize) = 0;
		virtual void mostrar() {
			for(size_t i=0;i<memory.size();i++) {
				cout<<"Bloque "<<memory[i].id<<": "<<memory[i].size<<" KB - "
					<<(memory[i].allocated ? "Ocupado" : "Libre")<<endl;
			}
		}
		virtual void guardarEnArchivo() {
			ofstream archivo(nombreArchivo.c_str(), ios::app);
			
			if(!archivo.is_open()) {
				cout<<"\nError al abrir el archivo"<<endl;
				return;
			}
			archivo<<"\n===== "<<nombre()<<" ====="<<endl;
			
			for(size_t i=0;i<memory.size();i++) {
				archivo<<"Bloque "<<memory[i].id<<": "<<memory[i].size<<" KB - "
					<<(memory[i].allocated ? "Ocupado" : "Libre")<<endl;
			}
			archivo.close();
			cout<<"\nEstado de memoria guardado en "<<nombreArchivo<<" correctamente"<<endl;
		}
		virtual string nombre() const = 0;
		virtual void agregarBloque(int &processSize) {
			memory.push_back(MemoryBlock(memory.size() + 1, processSize));
		}
		virtual void asignarBloques() {
			cout<<"Ingrese el numero de bloques de memoria: ";
			cin>>numProcesos;
			
			for(int i=0;i<numProcesos;i++) {
				cout<<"Tamanio del bloque "<<(i + 1)<< " (en KB): ";
				cin>>size;
				agregarBloque(size);
			}
		}
		virtual ~AsignacionMemoria() {}
};

class ListaEnlazada : public EstructuraDatosListaHash {
	private:
		NodoListaPila *inicio;
		
		void insertarAlInicio(int &valor) {
			NodoListaPila *nuevo = new NodoListaPila(valor);
			nuevo->sig = inicio;
			inicio = nuevo;
		}
		void insertarAlFinal(int &valor) {
			NodoListaPila *nuevo = new NodoListaPila(valor);
			nuevo->sig = NULL;
			
			if(inicio == NULL) {
				inicio = nuevo;
			}
			else {
				NodoListaPila *temp = inicio;
				
				while(temp->sig != NULL) {
					temp = temp->sig;
				}
				temp->sig = nuevo;
			}
		}
	public:
		ListaEnlazada() {
			inicio = NULL;
		}
		~ListaEnlazada() {
			while(inicio) {
				NodoListaPila *temp = inicio;
				inicio = inicio->sig;
				delete temp;
			}
		}
		void insertar(int &valor) {
			char opcion;
        
        	cout<<"\na. INSERTAR AL INICIO DE LA LISTA"<<endl;
        	cout<<"b. INSERTAR AL FINAL DE LA LISTA"<<endl;
        	cout<<"Digite una opcion: ";
        	cin>>opcion;
            
        	switch(opcion) {
        		case 'a':
        			insertarAlInicio(valor);
                	break;
                    
            	case 'b':
                	insertarAlFinal(valor);
                	break;
                    
            	default:
                	cout<<"\nOpcion no valida"<<endl;
        	}
		}
		void eliminar(int &valor) {
			if(inicio == NULL) {
				cout<<"\n"<<nombre()<<" VACIA"<<endl;
		    }
			else {
				NodoListaPila *temp = inicio;
				NodoListaPila *anterior = NULL;
				//Si el nodo a eliminar es el primero de la lista
				if((temp != NULL) && (temp->numero == valor)) {
					//Cambiar el puntero de inicio al siguiente nodo
					inicio = temp->sig;
					//Liberar la memoria del nodo eliminado
					delete temp;
					
					cout<<"\nNodo con valor "<<valor<<" eliminado correctamente"<<endl;
				}
				else {
					//Buscar el nodo a eliminar (en medio o al final)
					while((temp != NULL) && (temp->numero != valor)) {
						anterior = temp;
						temp = temp->sig;
					}
					//Si encontramos el nodo
					if(temp != NULL) {
						//Desenlazar el nodo encontrado
						anterior->sig = temp->sig;
						//Liberar la memoria del nodo eliminado
						delete temp;
						
						cout<<"\nNodo con valor "<<valor<<" eliminado correctamente"<<endl;
					}
					else {
						cout<<"\nValor no encontrado en la lista"<<endl;
					}
				}
			}
		}
		void mostrar() {
        	if(inicio == NULL) {
        		cout<<"\n"<<nombre()<<" VACIA"<<endl;
        	}
        	else {
        		NodoListaPila *temp = inicio;
            
            	while(temp != NULL) {
            		cout<<" ["<<temp->numero<<"] ";
                
                	if(temp->sig != NULL) {
                		cout<<" -> ";
                	}
                	else {
                		cout<<" -> NULL";
					}
                	temp = temp->sig;
            	}
        	}
        	cout<<"\n";
		}
		void guardarEnArchivo() {
			//Abre el archivo en modo "append" (añadir al final)
    		ofstream archivo(nombreArchivo.c_str(), ios::app);
    		
    		if(!archivo.is_open()) {
    			cout<<"\nError al abrir el archivo"<<endl;
			}
			else {
				//Escribe el nombre de la estructura
				archivo<<"===== "<<nombre()<<" ====="<<endl;
				//Recorre la lista y escribe los elementos
				NodoListaPila *temp = inicio;
				
				while(temp != NULL) {
					archivo<<" ["<<temp->numero<<"] ";
                
                	if(temp->sig != NULL) {
                		archivo<<" -> ";
                	}
                	else {
                		archivo<<" -> NULL";
					}
                	temp = temp->sig;
				}
				archivo<<"\n";	//salto de linea al final
				archivo.close();
				cout<<"\nEstructura guardada en "<<nombreArchivo<<" correctamente"<<endl;
			}
		}
		string nombre() const {
			return "LISTA ENLAZADA";
    	}
};

class Pila : public EstructuraDatosListaHash {
	private:
		NodoListaPila *cima;
		
	public:
		Pila() {
			cima = NULL;
		}
		~Pila() {
			while(cima) {
				NodoListaPila *temp = cima;
				cima = cima->sig;
				delete temp;
			}
		}
		void insertar(int &valor) {
			NodoListaPila *nuevo = new NodoListaPila(valor);
			nuevo->sig = cima;
			cima = nuevo;
		}
		void eliminar(int &valor) {
			if(cima == NULL) {
				cout<<"\n"<<nombre()<<" VACIA"<<endl;
			}
			else {
				NodoListaPila *temp = cima;
				cima = cima->sig;
				cout<<"\nNodo con valor "<<temp->numero<<" eliminado correctamente"<<endl;
				delete temp;
			}
		}
		void mostrar() {
			if(cima == NULL) {
				cout<<"\n"<<nombre()<<" VACIA"<<endl;
			}
			else {
				NodoListaPila *temp = cima;
				
				cout<<" [NULL] "<<endl;
				
				while(temp != NULL) {
					cout<<" ["<<temp->numero<<"] "<<endl;
					temp = temp->sig;
				}
			}
		}
		void guardarEnArchivo() {
			//Abre el archivo en modo "append" (añadir al final)
    		ofstream archivo(nombreArchivo.c_str(), ios::app);
    		
    		if(!archivo.is_open()) {
    			cout<<"\nError al abrir el archivo"<<endl;
			}
			else {
				//Escribe el nombre de la estructura
				archivo<<"===== "<<nombre()<<" ====="<<endl;
				//Recorre la lista y escribe los elementos
				NodoListaPila *temp = cima;
				
				archivo<<" [NULL] "<<endl;
				
				while(temp != NULL) {
					archivo<<" ["<<temp->numero<<"] "<<endl;
					temp = temp->sig;
				}
				archivo<<"\n";	//salto de linea al final
				archivo.close();
				cout<<"\nEstructura guardada en "<<nombreArchivo<<" correctamente"<<endl;
			}
		}
		virtual string nombre() const {
			return "PILA";
		}
};

class ArbolBinario : public EstructuraDatosListaHash {
	private:
		NodoBinarioAVL *raiz;
		
		NodoBinarioAVL *insertarNodo(NodoBinarioAVL *nodo, int valor) {
			if(!nodo) {
				return new NodoBinarioAVL(valor);
			}
			if(valor < nodo->numero) {
				nodo->izq = insertarNodo(nodo->izq, valor);
			}
			else {
				nodo->der = insertarNodo(nodo->der, valor);
			}
			return nodo;
		}
		NodoBinarioAVL *eliminarNodo(NodoBinarioAVL *nodo, int valor) {
			if(!nodo) {
				return nodo;
			}
			if(valor < nodo->numero) {
				nodo->izq = eliminarNodo(nodo->izq, valor);
			}
			else {
				if(valor > nodo->numero) {
					nodo->der = eliminarNodo(nodo->der, valor);
				}
				else {
					if(!nodo->izq) {
						NodoBinarioAVL *temp = nodo->der;
						delete nodo;
						return temp;
            		}
					else {
						if(!nodo->der) {
							NodoBinarioAVL *temp = nodo->izq;
							delete nodo;
							return temp;
						}
					}
					NodoBinarioAVL *temp = nodo->der;
					
					while(temp->izq) {
						temp = temp->izq;
					}
					nodo->numero = temp->numero;
					nodo->der = eliminarNodo(nodo->der, temp->numero);
				}
			}
			return nodo;
		}
		void mostrarArbol(NodoBinarioAVL *nodo, int contador = 0) {
			//Si el árbol está vacío
			if(nodo == NULL) {
				//Solo motrar el mensaje cuando contador sea cero (árbol está vacío)
				if(contador == 0) {
					cout<<"\n"<<nombre()<<" VACIO"<<endl;
				}
				return;
			}
			else {
				//Mostrar el lado "derecho" del árbol
				mostrarArbol(nodo->der, contador + 1);
				
				for(int i=0;i<contador;i++) {
					//Imprime esapcios vacíos
					cout<<"   ";
				}
				if(contador > 0) {
					cout<<"->";
				}
				//Imprime el nodo raíz
				cout<<nodo->numero<<endl;
				//Mostrar el lado "izquierdo del árbol
				mostrarArbol(nodo->izq, contador + 1);
			}
		}
		void guardar(NodoBinarioAVL *nodo, int contador = 0) {
			//Abre el archivo en modo "append" (añadir al final)
			ofstream archivo(nombreArchivo.c_str(), ios::app);
			
			if(!archivo.is_open()) {
				cout<<"\nError al abrir el archivo"<<endl;
			}
			else {
				if(nodo == NULL) {
					if(contador == 0) {
						archivo<<"\n"<<nombre()<<" VACIO"<<endl;
					}
					return;
				}
				else {
					guardar(nodo->der, contador + 1);
					
					for(int i=0;i<contador;i++) {
						archivo<<"   ";
					}
					if(contador > 0) {
						archivo<<"->";
					}
				}
				archivo<<nodo->numero<<endl;
				guardar(nodo->izq, contador + 1);
				archivo<<"\n";
				archivo.close();
			}
		}
		void liberar(NodoBinarioAVL *nodo) {
			if(!nodo) {
				return;
			}
			liberar(nodo->izq);
			liberar(nodo->der);
			delete nodo;
		}
		public:
			ArbolBinario() {
				raiz = NULL;
			}
			~ArbolBinario() {
				liberar(raiz);
			}
			void insertar(int &valor) {
				raiz = insertarNodo(raiz, valor);
			}
			void eliminar(int &valor) {
				raiz = eliminarNodo(raiz, valor);
			}
			void mostrar() {
				if(!raiz) {
					cout<<"\n"<<nombre()<<" VACIO"<<endl;
					return;
				}
				mostrarArbol(raiz);
				cout<<"\n";
			}
			void guardarEnArchivo() {
				//Abre el archivo en modo "append" (añadir al final)
				ofstream archivo(nombreArchivo.c_str(), ios::app);
				
				if(!archivo.is_open()) {
					cout<<"\nError al abrir el archivo"<<endl;
				}
				else {
					archivo<<"===== "<<nombre()<<" ====="<<endl;
					guardar(raiz);
					archivo.close();
					cout<<"\nEstructura guardada en "<<nombreArchivo<<" correctamente"<<endl;
				}
			}
			string nombre() const {
				return "ARBOL BINARIO";
			}
};

class ArbolAVL : public EstructuraDatosListaHash {
	private:
		NodoBinarioAVL *raiz;
		
		//Método para obtener la altura de un nodo
		int obtenerAltura(NodoBinarioAVL *nodo) {
			if(nodo != NULL) {
				return nodo->altura;
			}
			return 0;
		}
		//Método para obtener el factor de balance
		int obtenerBalance(NodoBinarioAVL *nodo) {
			if(nodo == NULL) {
				return 0;
			}
			return (obtenerAltura(nodo->izq) - obtenerAltura(nodo->der));
		}
		//Rotación simple a la derecha
		NodoBinarioAVL *rotarDerecha(NodoBinarioAVL *y) {
			NodoBinarioAVL *x = y->izq;
			NodoBinarioAVL *T2 = x->der;
			x->der = y;
			y->izq = T2;
			
			y->altura = (max(obtenerAltura(y->izq), obtenerAltura(y->der)) + 1);
			x->altura = (max(obtenerAltura(x->izq), obtenerAltura(x->der)) + 1);
			
			return x;
		}
		//Rotación simple a la izquierda
		NodoBinarioAVL *rotarIzquierda(NodoBinarioAVL *x) {
			NodoBinarioAVL *y = x->der;
			NodoBinarioAVL *T2 = y->izq;
			y->izq = x;
			x->der = T2;
			
			x->altura = (max(obtenerAltura(x->izq), obtenerAltura(x->der)) + 1);
			y->altura = (max(obtenerAltura(y->izq), obtenerAltura(y->der)) + 1);
			
			return y;
		}
		//Método para encontrar el valor mínimo en el sub-árbol
		NodoBinarioAVL *nodoMinimo(NodoBinarioAVL *nodo) {
			while(nodo->izq != NULL) {
				nodo = nodo->izq;
			}
			return nodo;
		}
		//Método para insertar un nodo en el árbol AVL
		NodoBinarioAVL *insertarNodo(NodoBinarioAVL *nodo, int &valor) {
			if(nodo == NULL) {
				return new NodoBinarioAVL(valor);
			}
			if(valor < nodo->numero) {
				nodo->izq = insertarNodo(nodo->izq, valor);
			}
			else if(valor > nodo->numero) {
				nodo->der = insertarNodo(nodo->der, valor);
			}
			else {
				return nodo;
			}
			nodo->altura = (1 + max(obtenerAltura(nodo->izq), obtenerAltura(nodo->der)));

        	int balance = obtenerBalance(nodo);

        	if((balance > 1) && (valor < nodo->izq->numero)) {
            	return rotarDerecha(nodo);
        	}
        	if((balance < -1) && (valor > nodo->der->numero)) {
            	return rotarIzquierda(nodo);
        	}
        	if((balance > 1) && (valor > nodo->izq->numero)) {
            	nodo->izq = rotarIzquierda(nodo->izq);
            	return rotarDerecha(nodo);
        	}
        	if((balance < -1) && (valor < nodo->der->numero)) {
            	nodo->der = rotarDerecha(nodo->der);
            	return rotarIzquierda(nodo);
        	}
        	return nodo;
		}
		//Método para eliminar un nodo del árbol AVL
		NodoBinarioAVL *eliminarNodo(NodoBinarioAVL *nodo, int &valor) {
			if(nodo == NULL) {
            	return nodo;
        	}
        	//Paso 1: Buscar el nodo a eliminar
        	if(valor < nodo->numero) {
            	nodo->izq = eliminarNodo(nodo->izq, valor);
        	}
			else if (valor > nodo->numero) {
            	nodo->der = eliminarNodo(nodo->der, valor);
        	}
        	else {
            	//Caso 1: Nodo sin hijos o con un solo hijo
            	if((nodo->izq == NULL) || (nodo->der == NULL)) {
                	NodoBinarioAVL *temp = nodo->izq ? nodo->izq : nodo->der;
                	
					if(temp == NULL) {
                    	temp = nodo;
                    	nodo = NULL;
                	}
					else {
                    	*nodo = *temp;
                	}
                	delete temp;
            	}
				else {
                	//Caso 2: Nodo con dos hijos
                	NodoBinarioAVL *temp = nodoMinimo(nodo->der);
                	nodo->numero = temp->numero;
                	nodo->der = eliminarNodo(nodo->der, temp->numero);
            	}	
        	}
        	if(nodo == NULL) {
            	return nodo;
        	}
        	//Paso 2: Actualizar la altura
        	nodo->altura = (1 + max(obtenerAltura(nodo->izq), obtenerAltura(nodo->der)));
        	//Paso 3: Obtener el balance del nodo actual
        	int balance = obtenerBalance(nodo);
        	//Paso 4: Aplicar las rotaciones necesarias
        	if((balance > 1) && (obtenerBalance(nodo->izq) >= 0)) {
            	return rotarDerecha(nodo);
        	}
        	if((balance > 1) && (obtenerBalance(nodo->izq) < 0)) {
            	nodo->izq = rotarIzquierda(nodo->izq);
            	return rotarDerecha(nodo);
        	}
        	if((balance < -1) && (obtenerBalance(nodo->der) <= 0)) {
            	return rotarIzquierda(nodo);
        	}
        	if((balance < -1) && (obtenerBalance(nodo->der) > 0)) {
            	nodo->der = rotarDerecha(nodo->der);
            	return rotarIzquierda(nodo);
        	}
        	cout<<"\nNodo eliminado correctamente"<<endl;
        	
        	return nodo;
		}
		//Método para mostrar el árbol AVL
		void mostrarArbol(NodoBinarioAVL *nodo, int contador = 0) {
			if(nodo == NULL) {
				if(contador == 0) {
					cout<<"\n"<<nombre()<<" VACIO"<<endl;
				}
				return;
			}
			else {
				mostrarArbol(nodo->der, contador + 1);
				
				for(int i=0;i<contador;i++) {
					cout<<"   ";
				}
				if(contador > 0) {
					cout<<"->";
				}
				cout<<nodo->numero<<endl;
				mostrarArbol(nodo->izq, contador + 1);
			}
		}
		void guardar(NodoBinarioAVL *nodo, int contador = 0) {
			//Abre el archivo en modo "append" (añadir al final)
			ofstream archivo(nombreArchivo.c_str(), ios::app);
			
			if(!archivo.is_open()) {
				cout<<"\nError al abrir el archivo"<<endl;
			}
			else {
				if(nodo == NULL) {
					if(contador == 0) {
						archivo<<"\n"<<nombre()<<" VACIO"<<endl;
					}
					return;
				}
				else {
					guardar(nodo->der, contador + 1);
					
					for(int i=0;i<contador;i++) {
						archivo<<"   ";
					}
					if(contador > 0) {
						archivo<<"->";
					}
				}
				archivo<<nodo->numero<<endl;
				guardar(nodo->izq, contador + 1);
				archivo<<"\n";
				archivo.close();
			}
		}
		//Función auxiliar para liberar memoria (destructor recursivo)
		void liberarMemoria(NodoBinarioAVL *nodo) {
			if(nodo != NULL) {
				liberarMemoria(nodo->izq);
				liberarMemoria(nodo->der);
				delete nodo;
			}
		}
	public:
		ArbolAVL() {
			raiz = NULL;
		}
		~ArbolAVL() {
			liberarMemoria(raiz);
		}
		void insertar(int &valor) {
			raiz = insertarNodo(raiz, valor);
		}
		void eliminar(int &valor) {
			raiz = eliminarNodo(raiz, valor);
		}
		void mostrar() {
			mostrarArbol(raiz);
			cout<<"\n";
		}
		void guardarEnArchivo() {
			//Abre el archivo en modo "append" (añadir al final)
			ofstream archivo(nombreArchivo.c_str(), ios::app);
			
			if(!archivo.is_open()) {
				cout<<"\nError al abrir el archivo"<<endl;
			}
			else {
				archivo<<"===== "<<nombre()<<" ====="<<endl;
				guardar(raiz);
				archivo.close();
				cout<<"\nEstructura guardada en "<<nombreArchivo<<" correctamente"<<endl;
			}
		}
		string nombre() const {
			return "ARBOL AVL";
		}
};

class ArbolB : public EstructuraDatosListaHash {
	private:
		NodoB *raiz;
		//Función para mostrar el árbol por niveles
		void mostrarPorNiveles() {
			if(raiz == NULL) {
				cout<<"\n"<<nombre()<<" VACIO"<<endl;
				return;
			}
			queue<pair<NodoB*, int> > cola; //Nota: espacio entre > >
			cola.push(make_pair(raiz, 0));
			int nivelActual = -1;
			
			while(!cola.empty()) {
				pair<NodoB*, int> actual = cola.front();
				cola.pop();
				NodoB *nodo = actual.first;
				int nivel = actual.second;
				//Imprimir encabezado de nivel cuando cambiamos de nivel
				if(nivel != nivelActual) {
					nivelActual = nivel;
					cout<<"\nNivel "<<nivel<<": ";
				}
				//Mostrar claves del nodo actual
				cout<<"[";
				
				for(int i=0;i<nodo->numClaves;i++) {
					cout<<nodo->claves[i];
					
					if(i < nodo->numClaves - 1) {
						cout<<"|";
					}
				}
				cout<<"] ";
				//Encolar los hijos si no es hoja
				if(!nodo->esHoja) {
					for(int i=0;i<=nodo->numClaves;i++) {
						if(nodo->hijos[i] != NULL) {
							cola.push(make_pair(nodo->hijos[i], nivel + 1));
						}
					}
				}
			}
			cout<<"\n";
		}
		void dividirHijo(NodoB *padre, int i, NodoB *hijo) {
			NodoB *nuevo = new NodoB;
			nuevo->esHoja = hijo->esHoja;
			nuevo->numClaves = ORDEN - 1;
			
			for(int j=0;j<ORDEN - 1;j++) {
				nuevo->claves[j] = hijo->claves[j + ORDEN];
			}
			if(!hijo->esHoja) {
				for(int j=0;j<ORDEN;j++) {
					nuevo->hijos[j] = hijo->hijos[j + ORDEN];
				}
			}
			hijo->numClaves = ORDEN - 1;
			
			for(int j=padre->numClaves;j>= i + 1;j--) {
				padre->hijos[j + 1] = padre->hijos[j];
			}
			padre->hijos[i + 1] = nuevo;
			
			for(int j=padre->numClaves - 1;j>=i;j--) {
				padre->claves[j + 1] = padre->claves[j];
			}
			padre->claves[i] = hijo->claves[ORDEN - 1];
			padre->numClaves++;
		}
		void insertarNoLleno(NodoB *nodo, int clave) {
			int i = nodo->numClaves - 1;
			
			if(nodo->esHoja) {
				while((i >= 0) && (clave < nodo->claves[i])) {
					nodo->claves[i + 1] = nodo->claves[i];
					i--;
				}
				nodo->claves[i + 1] = clave;
				nodo->numClaves++;
			}
			else {
				while((i >= 0) && (clave < nodo->claves[i])) {
					i--;
				}
				i++;
				
				if(nodo->hijos[i]->numClaves == 2 * ORDEN - 1) {
					dividirHijo(nodo, i, nodo->hijos[i]);
					
					if(clave > nodo->claves[i]) {
						i++;
					}
				}
				insertarNoLleno(nodo->hijos[i], clave);
			}
		}
		void eliminarClave(NodoB *nodo, int clave) {
			int i = 0;
			
			while((i < nodo->numClaves) && (clave > nodo->claves[i])) {
				i++;
			}
			//Caso 1: clave encontrada en este nodo
			if((i < nodo->numClaves) && (nodo->claves[i] == clave)) {
				if(nodo->esHoja) {
					//Caso 1a: es hoja, eliminar directamente
					for(int j=i;j<nodo->numClaves - 1;j++) {
						nodo->claves[j] = nodo->claves[j + 1];
					}
					nodo->numClaves--;
				}
				else {
					//Caso 1b: nodo interno
					NodoB *pred = nodo->hijos[i];
					
					if(pred->numClaves >= ORDEN) {
						int predClave = obtenerMaximo(pred);
						nodo->claves[i] = predClave;
						eliminarClave(pred, predClave);
					}
					else {
						NodoB *succ = nodo->hijos[i + 1];
						
						if(succ->numClaves >= ORDEN) {
							int succClave = obtenerMinimo(succ);
							nodo->claves[i] = succClave;
							eliminarClave(succ, succClave);
						}
						else {
							fusionar(nodo, i);
							eliminarClave(pred, clave);
						}
					}
				}
			}
			else {
				//Caso 2: clave no encontrada
				if(nodo->esHoja) {
					cout<<"\nClave "<<clave<<" no encontrada"<<endl;
					return;
				}
				bool enUltimo = (i == nodo->numClaves);
				
				if(nodo->hijos[i]->numClaves < ORDEN) {
					rellenar(nodo, i);
				}
				if((enUltimo) && (i > nodo->numClaves)) {
					eliminarClave(nodo->hijos[i - 1], clave);
				}
				else {
					eliminarClave(nodo->hijos[i], clave);
				}
			}
		}
		int obtenerMaximo(NodoB *nodo) {
			while(!nodo->esHoja) {
				nodo = nodo->hijos[nodo->numClaves];
			}
			return nodo->claves[nodo->numClaves - 1];
		}
		int obtenerMinimo(NodoB *nodo) {
			while(!nodo->esHoja) {
				nodo = nodo->hijos[0];
			}
			return nodo->claves[0];
		}
		void fusionar(NodoB *nodo, int idx) {
			NodoB *hijo = nodo->hijos[idx];
		    NodoB *hermano = nodo->hijos[idx + 1];
			
			hijo->claves[ORDEN - 1] = nodo->claves[idx];
			
			for(int i=0;i<hermano->numClaves;i++) {
				hijo->claves[i + ORDEN] = hermano->claves[i];
		    }
			if(!hijo->esHoja) {
				for(int i=0;i<=hermano->numClaves;i++) {
					hijo->hijos[i + ORDEN] = hermano->hijos[i];
				}
			}
			for(int i=idx + 1;i<nodo->numClaves;i++) {
				nodo->claves[i - 1] = nodo->claves[i];
		        nodo->hijos[i] = nodo->hijos[i + 1];
		    }
			hijo->numClaves += hermano->numClaves + 1;
			nodo->numClaves--;
			
			delete hermano;
		}
		void rellenar(NodoB *nodo, int idx) {
			if((idx > 0) && (nodo->hijos[idx - 1]->numClaves >= ORDEN)) {
				pedirPrestadoIzquierda(nodo, idx);
		    }
			else if((idx < nodo->numClaves) && (nodo->hijos[idx + 1]->numClaves >= ORDEN)) {
				pedirPrestadoDerecha(nodo, idx);
		    }
		    else {
		    	if(idx < nodo->numClaves) {
		    		fusionar(nodo, idx);
		        }
				else {
					fusionar(nodo, idx - 1);
		        }
		    }
		}
		void pedirPrestadoIzquierda(NodoB *nodo, int idx) {
			NodoB *hijo = nodo->hijos[idx];
			NodoB *hermano = nodo->hijos[idx - 1];
			
			for(int i=hijo->numClaves - 1;i>=0;i--) {
				hijo->claves[i + 1] = hijo->claves[i];
		    }
			if(!hijo->esHoja) {
				for(int i=hijo->numClaves;i>=0;i--) {
					hijo->hijos[i + 1] = hijo->hijos[i];
		        }
		    }
			hijo->claves[0] = nodo->claves[idx - 1];
			
			if(!hijo->esHoja) {
				hijo->hijos[0] = hermano->hijos[hermano->numClaves];
		    }
			nodo->claves[idx - 1] = hermano->claves[hermano->numClaves - 1];
			
			hijo->numClaves++;
		    hermano->numClaves--;
		}
		void pedirPrestadoDerecha(NodoB *nodo, int idx) {
			NodoB *hijo = nodo->hijos[idx];
		    NodoB *hermano = nodo->hijos[idx + 1];
			
			hijo->claves[hijo->numClaves] = nodo->claves[idx];
			
			if(!hijo->esHoja) {
				hijo->hijos[hijo->numClaves + 1] = hermano->hijos[0];
		    }
			nodo->claves[idx] = hermano->claves[0];
			
			for(int i=1;i<hermano->numClaves;i++) {
				hermano->claves[i - 1] = hermano->claves[i];
		    }
			if(!hermano->esHoja) {
				for(int i=1;i<=hermano->numClaves;i++) {
					hermano->hijos[i - 1] = hermano->hijos[i];
		        }
		    }
			hijo->numClaves++;
			hermano->numClaves--;
		}
		void mostrarPorNivelesArchivo() {
			//Abre el archivo en modo "append" (añadir al final)
			ofstream archivo(nombreArchivo.c_str(), ios::app);
			
			if(!archivo.is_open()) {
				cout<<"\nError al abrir el archivo"<<endl;
			}
			else {
				queue<pair<NodoB*, int> > cola;
				cola.push(make_pair(raiz, 0));
				int nivelActual = -1;
				
				while(!cola.empty()) {
					pair<NodoB*, int> actual = cola.front();
					cola.pop();
					NodoB *nodo = actual.first;
					int nivel = actual.second;
					
					if(nivel != nivelActual) {
						nivelActual = nivel;
						archivo<<"\nNivel "<<nivel<<": ";
					}
					archivo<<"[";
					
					for(int i=0;i<nodo->numClaves;i++) {
						archivo<<nodo->claves[i];
						
						if(i < nodo->numClaves - 1) {
							archivo<<"|";
						}
					}
					archivo<<"] ";
					
					if(!nodo->esHoja) {
						for(int i=0;i<=nodo->numClaves;i++) {
							if(nodo->hijos[i] != NULL) {
								cola.push(make_pair(nodo->hijos[i], nivel + 1));
							}
						}
					}
				}
			}
		    archivo<<"\n";
		    archivo.close();
		}
		void destruir(NodoB *nodo) {
			if(nodo != NULL) {
				if(!nodo->esHoja) {
					for(int i=0;i<=nodo->numClaves;i++) {
						destruir(nodo->hijos[i]);
		            }
		        }
		        delete nodo;
		    }
		}
	public:
		ArbolB() {
			raiz = NULL;
		}
		~ArbolB() {
			destruir(raiz);
		}
		void insertar(int &valor) {
			if(raiz == NULL) {
				raiz = new NodoB;
				raiz->claves[0] = valor;
				raiz->numClaves = 1;
			}
			else {
				if(raiz->numClaves == 2 * ORDEN - 1) {
					NodoB* nuevaRaiz = new NodoB;
					nuevaRaiz->esHoja = false;
					nuevaRaiz->hijos[0] = raiz;
					dividirHijo(nuevaRaiz, 0, raiz);
					int i = (valor < nuevaRaiz->claves[0]) ? 0 : 1;
					insertarNoLleno(nuevaRaiz->hijos[i], valor);
					raiz = nuevaRaiz;
				}
				else {
					insertarNoLleno(raiz, valor);
				}
			}
		}
		void eliminar(int &valor) {
			if(raiz == NULL) {
				cout<<"\n"<<nombre()<<" VACIO"<<endl;
			}
			else {
				eliminarClave(raiz, valor);
				//Si la raíz quedó sin claves y no es hoja, descender al primer hijo
				if(raiz->numClaves == 0) {
					NodoB *temp = raiz;
					
					if(!raiz->esHoja) {
						raiz = raiz->hijos[0];
					}
					else {
						raiz = NULL;
					}
					delete temp;
				}
			}
		}
		void mostrar() {
			if(raiz == NULL) {
				cout<<"\n"<<nombre()<<" VACIO"<<endl;
			}
			else {
				mostrarPorNiveles();
			}
		}
		void guardarEnArchivo() {
			//Abre el archivo en modo "append" (añadir al final)
			ofstream archivo(nombreArchivo.c_str(), ios::app);
			
			if(!archivo.is_open()) {
				cout<<"\nError al abrir el archivo"<<endl;
			}
			else {
				archivo<<"===== "<<nombre()<<" POR NIVELES ====="<<endl;
				mostrarPorNivelesArchivo();
				archivo.close();
				cout<<"\nEstructura guardada en "<<nombreArchivo<<" correctamente"<<endl;
			}
		}
		string nombre() const {
			return "ARBOL B";
		}
};

class TablaHash : public EstructuraDatosListaHash {
	private:
		static const int SIZE = 10;
	    list<string> table[SIZE];  //Array de listas para encadenamiento
		
		int hashFunction(const string &key) {
			int sum = 0;
			
			for(size_t i=0;i<key.length();i++) {
				sum += int(key[i]);
	        }
			return sum % SIZE;
		}
	public:
		void insertar(int &valor) {
			cout<<"Ingrese el texto a asociar al indice: ";
			string texto;
			cin.ignore();
			getline(cin, texto);
	        
			int index = valor % SIZE; //Usamos el valor como índice
			table[index].push_back(texto);
			
			cout<<"'"<<texto<<"'"<<" Insertado en el indice "<<index<<endl;
		}
		void eliminar(int &valor) {
			int index = valor % SIZE; //El valor es el índice a eliminar
			
			if(table[index].empty()) {
				cout<<"\nNo hay elementos en el indice "<<index<<endl;
				return;
	        }
			cout<<"\nElementos en el indice "<<index<<":"<<endl;
			int counter = 0;
			
			for(list<string>::iterator it=table[index].begin();it!=table[index].end();it++) {
				cout<<counter++<<": "<<*it<<endl;
	        }
			cout<<"\nIngrese la posicion a eliminar (0 - "<<table[index].size()-1<<"): ";
			int pos;
			cin>>pos;
			
			if((pos >= 0) && (pos < table[index].size())) {
				list<string>::iterator it = table[index].begin();
	            advance(it, pos);
	            table[index].erase(it);
	            
				cout<<"\nElemento eliminado del indice "<<index<<endl;
	        }
			else {
				cout<<"\nPosicion invalida"<<endl;
	        }
	    }
		void mostrar() {
			for(int i=0;i<SIZE;i++) {
				cout<<"["<<i<<"]: ";
				
				for(list<string>::iterator it=table[i].begin();it!=table[i].end();it++) {
					cout<<*it<<" -> ";
	            }
				cout<<"NULL"<<endl;
	        }
	    }
		void guardarEnArchivo() {
			ofstream archivo(nombreArchivo.c_str(), ios::app);
			
			if(!archivo.is_open()) {
	            cout<<"\nError al abrir el archivo"<<endl;
	            return;
	        }
	        archivo<<"===== "<<nombre()<<" ====="<<endl;
			
			for(int i=0;i<SIZE;i++) {
				archivo<<"["<<i<<"]: ";
				
				for(list<string>::iterator it=table[i].begin();it!=table[i].end();it++) {
					archivo<<*it<<" -> ";
	            }
	            archivo<<"NULL"<<endl;
	        }
			archivo.close();
			cout<<"\nEstructura guardada en "<<nombreArchivo<<" correctamente"<<endl;
	    }
		string nombre() const {
			return "TABLA HASH";
	    }
};

class PrimerAjuste : public AsignacionMemoria {
	public:
		PrimerAjuste() {
			processId = 1;
		}
		void insertar(int &processSize) {
			for(size_t i=0;i<memory.size();i++) {
				if((!memory[i].allocated) && (memory[i].size >= processSize)) {
					memory[i].allocated = true;
					
					cout<<"\nProceso "<<processId<<" asignado al bloque "<<memory[i].id<<endl;
					
					processId++;
					return;
				}
			}
			cout<<"\nNo se encontro espacio para el proceso "<<processId<<endl;
		}
		string nombre() const {
			return "PRIMER AJUSTE";
		}
};

class MejorAjuste : public AsignacionMemoria {
	public:
		MejorAjuste() {
			processId = 1;
		}
		void insertar(int &processSize) {
			int bestIndex = -1;
			int minSize = INT_MAX;
			
			for(size_t i=0;i<memory.size();i++) {
				if((!memory[i].allocated) && (memory[i].size >= processSize)
					&& (memory[i].size < minSize)) {
						minSize = memory[i].size;
						bestIndex = i;
					}
			}
			if(bestIndex != -1) {
				memory[bestIndex].allocated = true;
				
				cout<<"\nProceso "<<processId<<" asignado al bloque "
					<<memory[bestIndex].id<<endl;
				
				processId++;
				return;
			}
			cout<<"\nNo se encontro espacio para el proceso "<<processId<<endl;
		}
		string nombre() const {
			return "MEJOR AJUSTE";
		}
};

class PeorAjuste : public AsignacionMemoria {
	public:
		PeorAjuste() {
			processId = 1;
		}
		void insertar(int &processSize) {
			int worstIndex = -1;
			int maxSize = -1;
			
			for(size_t i=0;i<memory.size();i++) {
				if((!memory[i].allocated) && (memory[i].size >= processSize)
					&& (memory[i].size >= maxSize)) {
						maxSize = memory[i].size;
						worstIndex = i;
					}
			}
			if(worstIndex != -1) {
				memory[worstIndex].allocated = true;
				
				cout<<"\nProceso "<<processId<<" asignado al bloque "
					<<memory[worstIndex].id<<endl;
				
				processId++;	
				return;
			}
			cout<<"\nNo se encontro espacio para el proceso "<<processId<<endl;
		}
		string nombre() const {
			return "PEOR AJUSTE";
		}
};

class SiguienteAjuste : public AsignacionMemoria {
	public:
		SiguienteAjuste() {
			processId = 1;
		}
		void insertar(int &processSize) {
			int n = memory.size();
			int ultimaPosicion = 0;
			int inicio = ultimaPosicion;
			int i = inicio;
			
			do {
				if((!memory[i].allocated) && (memory[i].size >= processSize)) {
					memory[i].allocated = true;
					ultimaPosicion = i;
					
					cout<<"\nProceso "<<processId<<" asignado al bloque "
						<<memory[i].id<<endl;
						
						processId++;
						return;
				}
				i = (i + 1) % n;
			}
			while(i != inicio);
			
			cout<<"\nNo se encontro espacio para el proceso "<<processId<<endl;
		}
		string nombre() const {
			return "SIGUIENTE AJUSTE";
		}
};

void menuListaHash(EstructuraDatosListaHash *estructura) {
	int opc = 0, valor = 0;
	bool esPila = (dynamic_cast<Pila*> (estructura) != NULL);
	bool esHash = (dynamic_cast<TablaHash*> (estructura) != NULL);
	
	while(opc != 5) {
		cout<<"1. INSERTAR ELEMENTO"<<endl;
		cout<<"2. ELIMINAR ELEMENTO"<<endl;
		cout<<"3. MOSTRAR ESTRUCTURA"<<endl;
		cout<<"4. GUARDAR ESTRUCTURA (.txt)"<<endl;
		cout<<"5. REGRESAR AL MENU PRINCIPAL"<<endl;
		cout<<"Digite una opcion: ";
		cin>>opc;
		
		switch(opc) {
			case 1:
				if(!esHash) {
					cout<<"\nIngrese el valor que desea almacenar: ";
					cin>>valor;
				}
				else {
					cout<<"\nIngrese el indice donde desea almacenar (0 - 9): ";
					cin>>valor;
				}
				estructura->insertar(valor);
				break;
				
			case 2:
				if((!esPila) && (!esHash)) {
					cout<<"\nIngrese el valor que desea eliminar: ";
					cin>>valor;
				}
				else {
					if(esHash) {
						cout<<"\nIngrese el indice que desea eliminar (0 - 9): ";
						cin>>valor;
					}
					else {
						cout<<"\nSe eliminara el ultimo valor ingresado"<<endl;
					}
				}
				estructura->eliminar(valor);
				break;
				
			case 3:
				cout<<"\nMostrando estructura..."<<endl;
				estructura->mostrar();
				break;
				
			case 4:
				cout<<"\nGuardando estructura..."<<endl;
				estructura->guardarEnArchivo();
				break;
				
			case 5:
				cout<<"\nRegresando al menu principal...";
				break;
				
			default:
				cout<<"\nOpcion no valida, vuelva a intentarlo"<<endl;
		}
		cout<<"\n";
	}
}

void menuAsignacionMemoria(AsignacionMemoria *asignacion) {
	int opc = 0, size = 0;
	
	while(opc != 4) {
		cout<<"1. INSERTAR PROCESO"<<endl;
		cout<<"2. MOSTRAR ESTADO DE MEMORIA"<<endl;
		cout<<"3. GUARDAR ESTADO DE MEMORIA (.tx)"<<endl;
		cout<<"4. REGRESAR AL MENU PRINCIPAL"<<endl;
		cout<<"Digite una opcion: ";
		cin>>opc;
		
		switch(opc) {
			case 1:
				cout<<"\nIngrese el tamanio del proceso (en KB): ";
				cin>>size;
				asignacion->insertar(size);
				break;
				
			case 2:
				cout<<"\nEstado actual de la memoria:"<<endl;
				asignacion->mostrar();
				break;
				
			case 3:
				cout<<"\nGuardando estado de la memoria..."<<endl;
				asignacion->guardarEnArchivo();
				break;
				
			case 4:
				cout<<"\nRegresando al menu principal...";
				break;
				
			default:
				cout<<"\nOpcion no valida, vuelva a intentarlo"<<endl;
		}
		cout<<"\n";
	}
}

void menuPrincipal() {
	cout<<"\n";
	int opc = 0;
	ListaEnlazada lista;Pila pila;ArbolBinario arbolBinario;ArbolAVL arbolAvl;ArbolB arbolB;
	TablaHash hash;PrimerAjuste primerA;MejorAjuste mejorA;PeorAjuste peorA;
	SiguienteAjuste siguienteA;
	
	while(opc != 11) {
		cout<<"===== MENU PRINCIPAL ====="<<endl;
		cout<<"1. "<<lista.nombre()<<endl;
		cout<<"2. "<<pila.nombre()<<endl;
		cout<<"3. "<<arbolBinario.nombre()<<endl;
		cout<<"4. "<<arbolAvl.nombre()<<endl;
		cout<<"5. "<<arbolB.nombre()<<endl;
		cout<<"6. "<<hash.nombre()<<endl;
		cout<<"7. "<<primerA.nombre()<<endl;
		cout<<"8. "<<mejorA.nombre()<<endl;
		cout<<"9. "<<peorA.nombre()<<endl;
		cout<<"10. "<<siguienteA.nombre()<<endl;
		cout<<"11. SALIR DEL PROGRAMA"<<endl;
		cout<<"Digite una opcion: ";
		cin>>opc;
		
		switch(opc) {
			case 1:
				cout<<"\n===== MENU "<<lista.nombre()<<" ====="<<endl;
				menuListaHash(&lista);
				break;
				
			case 2:
				cout<<"\n===== MENU "<<pila.nombre()<<" ====="<<endl;
				menuListaHash(&pila);
				break;
				
			case 3:
				cout<<"\n===== MENU "<<arbolBinario.nombre()<<" ====="<<endl;
				menuListaHash(&arbolBinario);
				break;
			
			case 4:
				cout<<"\n===== MENU "<<arbolAvl.nombre()<<" ====="<<endl;
				menuListaHash(&arbolAvl);
				break;
				
			case 5:
				cout<<"\n===== MENU "<<arbolB.nombre()<<" ====="<<endl;
				menuListaHash(&arbolB);
				break;
				
			case 6:
				cout<<"\n===== MENU "<<hash.nombre()<<" ====="<<endl;
				menuListaHash(&hash);
				break;
				
			case 7:
				cout<<"\n===== "<<primerA.nombre()<<" ====="<<endl;
				primerA.asignarBloques();
				cout<<"\n";
				menuAsignacionMemoria(&primerA);
				break;
				
			case 8:
				cout<<"\n===== "<<mejorA.nombre()<<" ====="<<endl;
				mejorA.asignarBloques();
				cout<<"\n";
				menuAsignacionMemoria(&mejorA);
				break;
				
			case 9:
				cout<<"\n===== "<<peorA.nombre()<<" ====="<<endl;
				peorA.asignarBloques();
				cout<<"\n";
				menuAsignacionMemoria(&peorA);
				break;
				
			case 10:
				cout<<"\n===== "<<siguienteA.nombre()<<" ====="<<endl;
				siguienteA.asignarBloques();
				cout<<"\n";
				menuAsignacionMemoria(&siguienteA);
				break;	
				
			case 11:
				cout<<"\nSaliendo del programa...";
				break;
				
			default:
				cout<<"\nOpcion no valida, vuelva a intentarlo"<<endl;
		}
		cout<<"\n";
	}
}

int main() {
	cout<<"PROYECTO FINAL GESTION DE MEMORIA"<<endl;
	
	menuPrincipal();
	
	return 0;
}
