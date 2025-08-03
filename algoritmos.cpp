#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Proceso {
    string id;
    int llegada;
    int ejecucion;
    int inicio = 0;
    int espera = 0;
    int retorno = 0;
    bool atendido = false;
};

void reiniciarProcesos(vector<Proceso>& original, vector<Proceso>& copia) {
    copia = original;
    for (auto& p : copia) {
        p.inicio = 0;
        p.espera = 0;
        p.retorno = 0;
        p.atendido = false;
    }
}

// Algoritmo FCFS
void simularFCFS(vector<Proceso> procesos) {
    sort(procesos.begin(), procesos.end(), [](Proceso a, Proceso b) {
        return a.llegada < b.llegada;
    });

    int tiempo = 0;
    float sumaEspera = 0, sumaRetorno = 0;

    cout << "\n[FCFS] Secuencia de ejecución: ";
    for (auto& p : procesos) {
        if (tiempo < p.llegada) tiempo = p.llegada;
        p.inicio = tiempo;
        p.espera = tiempo - p.llegada;
        tiempo += p.ejecucion;
        p.retorno = tiempo - p.llegada;
        sumaEspera += p.espera;
        sumaRetorno += p.retorno;
        cout << p.id << " -> ";
    }
    cout << "FIN\n";
    cout << "Tiempo promedio de espera: " << sumaEspera / procesos.size() << endl;
    cout << "Tiempo promedio de retorno: " << sumaRetorno / procesos.size() << endl;
}

// Algoritmo SSTF
void simularSSTF(vector<Proceso> procesos) {
    int tiempo = 0;
    float sumaEspera = 0, sumaRetorno = 0;
    int completados = 0;

    cout << "\n[SSTF] Secuencia de ejecución: ";
    while (completados < procesos.size()) {
        vector<Proceso*> disponibles;
        for (auto& p : procesos) {
            if (!p.atendido && p.llegada <= tiempo)
                disponibles.push_back(&p);
        }

        if (disponibles.empty()) {
            tiempo++;
            continue;
        }

        auto siguiente = *min_element(disponibles.begin(), disponibles.end(), [](Proceso* a, Proceso* b) {
            return a->ejecucion < b->ejecucion;
        });

        siguiente->inicio = tiempo;
        siguiente->espera = tiempo - siguiente->llegada;
        tiempo += siguiente->ejecucion;
        siguiente->retorno = tiempo - siguiente->llegada;
        siguiente->atendido = true;
        sumaEspera += siguiente->espera;
        sumaRetorno += siguiente->retorno;
        cout << siguiente->id << " -> ";
        completados++;
    }

    cout << "FIN\n";
    cout << "Tiempo promedio de espera: " << sumaEspera / procesos.size() << endl;
    cout << "Tiempo promedio de retorno: " << sumaRetorno / procesos.size() << endl;
}

// Algoritmo SCAN
void simularSCAN(vector<Proceso> procesos) {
    sort(procesos.begin(), procesos.end(), [](Proceso a, Proceso b) {
        return a.llegada < b.llegada;
    });

    int tiempo = 0;
    float sumaEspera = 0, sumaRetorno = 0;
    int completados = 0;

    cout << "\n[SCAN] Secuencia de ejecución: ";

    while (completados < procesos.size()) {
        bool ejecutado = false;
        for (auto& p : procesos) {
            if (!p.atendido && p.llegada <= tiempo) {
                p.inicio = tiempo;
                p.espera = tiempo - p.llegada;
                tiempo += p.ejecucion;
                p.retorno = tiempo - p.llegada;
                p.atendido = true;
                sumaEspera += p.espera;
                sumaRetorno += p.retorno;
                cout << p.id << " -> ";
                completados++;
                ejecutado = true;
            }
        }
        if (!ejecutado) tiempo++;
    }

    cout << "FIN\n";
    cout << "Tiempo promedio de espera: " << sumaEspera / procesos.size() << endl;
    cout << "Tiempo promedio de retorno: " << sumaRetorno / procesos.size() << endl;
}

// Algoritmo C-SCAN
void simularCSCAN(vector<Proceso> procesos) {
    sort(procesos.begin(), procesos.end(), [](Proceso a, Proceso b) {
        return a.llegada < b.llegada;
    });

    int tiempo = 0;
    float sumaEspera = 0, sumaRetorno = 0;
    int completados = 0;
    int index = 0;

    cout << "\n[C-SCAN] Secuencia de ejecución: ";
    while (completados < procesos.size()) {
        if (!procesos[index].atendido && procesos[index].llegada <= tiempo) {
            procesos[index].inicio = tiempo;
            procesos[index].espera = tiempo - procesos[index].llegada;
            tiempo += procesos[index].ejecucion;
            procesos[index].retorno = tiempo - procesos[index].llegada;
            procesos[index].atendido = true;
            sumaEspera += procesos[index].espera;
            sumaRetorno += procesos[index].retorno;
            cout << procesos[index].id << " -> ";
            completados++;
        }
        index = (index + 1) % procesos.size();
        if (index == 0) tiempo++; // simula el "rebobinado"
    }

    cout << "FIN\n";
    cout << "Tiempo promedio de espera: " << sumaEspera / procesos.size() << endl;
    cout << "Tiempo promedio de retorno: " << sumaRetorno / procesos.size() << endl;
}

int main() {
    int n;
    cout << "Ingrese el número de procesos: ";
    cin >> n;

    vector<Proceso> procesos;
    for (int i = 0; i < n; i++) {
        Proceso p;
        cout << "\nIngrese ID del proceso (ej. P1): ";
        cin >> p.id;
        cout << "Ingrese tiempo de llegada: ";
        cin >> p.llegada;
        cout << "Ingrese tiempo de ejecución: ";
        cin >> p.ejecucion;
        procesos.push_back(p);
    }

    vector<Proceso> copia;

    // FCFS
    reiniciarProcesos(procesos, copia);
    simularFCFS(copia);

    // SSTF
    reiniciarProcesos(procesos, copia);
    simularSSTF(copia);

    // SCAN
    reiniciarProcesos(procesos, copia);
    simularSCAN(copia);

    // C-SCAN
    reiniciarProcesos(procesos, copia);
    simularCSCAN(copia);

    return 0;
}
