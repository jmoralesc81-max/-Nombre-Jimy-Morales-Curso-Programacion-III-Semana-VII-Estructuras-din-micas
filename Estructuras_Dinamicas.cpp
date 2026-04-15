#include <iostream>
using namespace std;

struct Nodo {
    int dato;
    Nodo* siguiente;
};

Nodo* pila = NULL;
Nodo* colaFrente = NULL;
Nodo* colaFinal = NULL;
Nodo* lista = NULL;

int contPares = 0;
int contImpares = 0;

void push(int valor) {
    Nodo* nuevo = new Nodo();
    nuevo->dato = valor;
    nuevo->siguiente = pila;
    pila = nuevo;
}

void pop() {
    if (pila == NULL) {
        cout << "La pila esta vacia\n";
        return;
    }
    Nodo* aux = pila;
    pila = pila->siguiente;
    delete aux;
    cout << "Elemento eliminado de la pila\n";
}

void mostrarPila() {
    Nodo* aux = pila;
    cout << "Pila: ";
    while (aux != NULL) {
        cout << aux->dato << " -> ";
        aux = aux->siguiente;
    }
    cout << "NULL\n";
}

void enqueue(int valor) {
    Nodo* nuevo = new Nodo();
    nuevo->dato = valor;
    nuevo->siguiente = NULL;

    if (colaFinal == NULL) {
        colaFrente = colaFinal = nuevo;
    } else {
        colaFinal->siguiente = nuevo;
        colaFinal = nuevo;
    }
}

void dequeue() {
    if (colaFrente == NULL) {
        cout << "La cola esta vacia\n";
        return;
    }
    Nodo* aux = colaFrente;
    colaFrente = colaFrente->siguiente;

    if (colaFrente == NULL) {
        colaFinal = NULL;
    }

    delete aux;
    cout << "Elemento eliminado de la cola\n";
}

void mostrarCola() {
    Nodo* aux = colaFrente;
    cout << "Cola: ";
    while (aux != NULL) {
        cout << aux->dato << " -> ";
        aux = aux->siguiente;
    }
    cout << "NULL\n";
}

void insertarLista(int valor) {
    Nodo* nuevo = new Nodo();
    nuevo->dato = valor;
    nuevo->siguiente = lista;
    lista = nuevo;
}

void mostrarLista() {
    Nodo* aux = lista;
    cout << "Lista (negativos): ";
    while (aux != NULL) {
        cout << aux->dato << " -> ";
        aux = aux->siguiente;
    }
    cout << "NULL\n";
}

void liberarMemoria() {
    while (pila != NULL) pop();
    while (colaFrente != NULL) dequeue();

    Nodo* aux;
    while (lista != NULL) {
        aux = lista;
        lista = lista->siguiente;
        delete aux;
    }
}

void clasificarNumero(int num) {
    if (num < 0 && num != -1) {
        insertarLista(num);
    } else if (num % 2 == 0) {
        enqueue(num);
        contPares++;
    } else {
        push(num);
        contImpares++;
    }
}

int main() {
    int opcion, num;

    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Ingresar numero\n";
        cout << "2. Mostrar pila\n";
        cout << "3. Mostrar cola\n";
        cout << "4. Mostrar lista\n";
        cout << "5. Eliminar de pila\n";
        cout << "6. Eliminar de cola\n";
        cout << "7. Estadisticas\n";
        cout << "8. Salir\n";
        cout << "Seleccione: ";
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Entrada invalida\n";
            continue;
        }

        switch (opcion) {
            case 1:
                cout << "Ingrese numero (-1 para terminar): ";
                cin >> num;

                if (num == -1) {
                    cout << "Fin de ingreso\n";
                } else {
                    clasificarNumero(num);
                }
                break;

            case 2:
                mostrarPila();
                break;

            case 3:
                mostrarCola();
                break;

            case 4:
                mostrarLista();
                break;

            case 5:
                pop();
                break;

            case 6:
                dequeue();
                break;

            case 7:
                cout << "Pares: " << contPares << endl;
                cout << "Impares: " << contImpares << endl;
                break;

            case 8:
                liberarMemoria();
                cout << "Saliendo...\n";
                break;

            default:
                cout << "Opcion invalida\n";
        }

    } while (opcion != 8);

    cout << "\n Jimy Aroldo Morales Carranza\n";

    return 0;
}