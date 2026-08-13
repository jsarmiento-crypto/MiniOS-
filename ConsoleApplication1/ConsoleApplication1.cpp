// ConsoleApplication1.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>
#include <memory>
#include <string>
#include <random>

enum class ProcessState { NEW, READY, RUNNING, TERMINATED };

struct PCB {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int priority;
    int initial_priority;

    int start_time = -1;
    int completion_time = 0;
    int waiting_time = 0;
    int turnaround_time = 0;
    int response_time = -1;
    int time_in_ready = 0;

    ProcessState state = ProcessState::NEW;

    PCB(int id, int arrival, int burst, int prio = 0)
        : pid(id), arrival_time(arrival), burst_time(burst),
        remaining_time(burst), priority(prio), initial_priority(prio) {}
};

struct GanttSlot {
    int time;
    int pid; // -1 indica IDLE
};

// Estrategia Base
class ISchedulerStrategy {
public:
    virtual ~ISchedulerStrategy() = default;
    virtual std::string getName() const = 0;
    virtual void schedule(std::vector<PCB>& processes, std::vector<GanttSlot>& gantt) = 0;
};

// 1. FCFS
class FCFSScheduler : public ISchedulerStrategy {
public:
    std::string getName() const override { return "FCFS (First-Come, First-Served)"; }
    void schedule(std::vector<PCB>& processes, std::vector<GanttSlot>& gantt) override {
        std::sort(processes.begin(), processes.end(), [](const PCB& a, const PCB& b) {
            return a.arrival_time < b.arrival_time;
            });

        int current_time = 0;
        for (auto& p : processes) {
            while (current_time < p.arrival_time) {
                gantt.push_back({ current_time, -1 });
                current_time++;
            }
            p.state = ProcessState::RUNNING;
            p.start_time = current_time;
            p.response_time = p.start_time - p.arrival_time;

            for (int t = 0; t < p.burst_time; ++t) {
                gantt.push_back({ current_time, p.pid });
                current_time++;
            }

            p.completion_time = current_time;
            p.turnaround_time = p.completion_time - p.arrival_time;
            p.waiting_time = p.turnaround_time - p.burst_time;
            p.state = ProcessState::TERMINATED;
        }
    }
};

// 2. SJF No Apropiativo
class SJFNonPreemptive : public ISchedulerStrategy {
public:
    std::string getName() const override { return "SJF (Shortest Job First) - No Apropiativo"; }
    void schedule(std::vector<PCB>& processes, std::vector<GanttSlot>& gantt) override {
        int current_time = 0, completed = 0, n = static_cast<int>(processes.size());
        while (completed < n) {
            int idx = -1, min_burst = 1e9;
            for (int i = 0; i < n; ++i) {
                if (processes[i].arrival_time <= current_time && processes[i].state != ProcessState::TERMINATED) {
                    if (processes[i].burst_time < min_burst) {
                        min_burst = processes[i].burst_time;
                        idx = i;
                    }
                }
            }
            if (idx == -1) {
                gantt.push_back({ current_time, -1 });
                current_time++;
                continue;
            }
            PCB& p = processes[idx];
            p.state = ProcessState::RUNNING;
            p.start_time = current_time;
            p.response_time = p.start_time - p.arrival_time;

            for (int t = 0; t < p.burst_time; ++t) {
                gantt.push_back({ current_time, p.pid });
                current_time++;
            }

            p.completion_time = current_time;
            p.turnaround_time = p.completion_time - p.arrival_time;
            p.waiting_time = p.turnaround_time - p.burst_time;
            p.state = ProcessState::TERMINATED;
            completed++;
        }
    }
};

// 3. SRTF (SJF Apropiativo)
class SRTFScheduler : public ISchedulerStrategy {
public:
    std::string getName() const override { return "SRTF (Shortest Remaining Time First)"; }
    void schedule(std::vector<PCB>& processes, std::vector<GanttSlot>& gantt) override {
        int current_time = 0, completed = 0, n = static_cast<int>(processes.size());
        while (completed < n) {
            int idx = -1, min_remaining = 1e9;
            for (int i = 0; i < n; ++i) {
                if (processes[i].arrival_time <= current_time && processes[i].state != ProcessState::TERMINATED) {
                    if (processes[i].remaining_time < min_remaining && processes[i].remaining_time > 0) {
                        min_remaining = processes[i].remaining_time;
                        idx = i;
                    }
                }
            }
            if (idx == -1) {
                gantt.push_back({ current_time, -1 });
                current_time++;
                continue;
            }
            PCB& p = processes[idx];
            p.state = ProcessState::RUNNING;
            if (p.response_time == -1) {
                p.response_time = current_time - p.arrival_time;
                p.start_time = current_time;
            }

            gantt.push_back({ current_time, p.pid });
            p.remaining_time--;
            current_time++;

            if (p.remaining_time == 0) {
                p.completion_time = current_time;
                p.turnaround_time = p.completion_time - p.arrival_time;
                p.waiting_time = p.turnaround_time - p.burst_time;
                p.state = ProcessState::TERMINATED;
                completed++;
            }
            else {
                p.state = ProcessState::READY;
            }
        }
    }
};

// 4. Round Robin
class RoundRobinScheduler : public ISchedulerStrategy {
private:
    int quantum;
public:
    explicit RoundRobinScheduler(int q) : quantum(q) {}
    std::string getName() const override { return "Round Robin (Quantum = " + std::to_string(quantum) + ")"; }
    void schedule(std::vector<PCB>& processes, std::vector<GanttSlot>& gantt) override {
        int current_time = 0, completed = 0, n = static_cast<int>(processes.size());
        std::queue<int> ready_q;
        std::vector<bool> in_queue(n, false);

        auto check_arrivals = [&](int time) {
            for (int i = 0; i < n; ++i) {
                if (processes[i].arrival_time <= time && !in_queue[i] && processes[i].state != ProcessState::TERMINATED) {
                    ready_q.push(i);
                    in_queue[i] = true;
                    processes[i].state = ProcessState::READY;
                }
            }
            };

        check_arrivals(current_time);

        while (completed < n) {
            if (ready_q.empty()) {
                gantt.push_back({ current_time, -1 });
                current_time++;
                check_arrivals(current_time);
                continue;
            }

            int idx = ready_q.front();
            ready_q.pop();
            PCB& p = processes[idx];
            p.state = ProcessState::RUNNING;

            if (p.response_time == -1) {
                p.response_time = current_time - p.arrival_time;
                p.start_time = current_time;
            }

            int slice = std::min(quantum, p.remaining_time);
            for (int t = 0; t < slice; ++t) {
                gantt.push_back({ current_time, p.pid });
                current_time++;
                p.remaining_time--;
                check_arrivals(current_time);
            }

            if (p.remaining_time == 0) {
                p.completion_time = current_time;
                p.turnaround_time = p.completion_time - p.arrival_time;
                p.waiting_time = p.turnaround_time - p.burst_time;
                p.state = ProcessState::TERMINATED;
                completed++;
            }
            else {
                p.state = ProcessState::READY;
                ready_q.push(idx);
            }
        }
    }
};

// 5. Prioridades (Con y Sin Aging)
class PriorityAgingScheduler : public ISchedulerStrategy {
private:
    bool use_aging;
    int aging_threshold;
public:
    PriorityAgingScheduler(bool aging, int threshold = 3)
        : use_aging(aging), aging_threshold(threshold) {}

    std::string getName() const override {
        return use_aging ? "Prioridades (Con Aging)" : "Prioridades (Sin Aging)";
    }

    void schedule(std::vector<PCB>& processes, std::vector<GanttSlot>& gantt) override {
        int current_time = 0, completed = 0, n = static_cast<int>(processes.size());

        while (completed < n) {
            if (use_aging) {
                for (int i = 0; i < n; ++i) {
                    if (processes[i].arrival_time <= current_time && processes[i].state != ProcessState::TERMINATED) {
                        processes[i].time_in_ready++;
                        if (processes[i].time_in_ready >= aging_threshold && processes[i].priority > 0) {
                            processes[i].priority--;
                            processes[i].time_in_ready = 0;
                        }
                    }
                }
            }

            int highest_prio_idx = -1, best_priority = 1e9;
            for (int i = 0; i < n; ++i) {
                if (processes[i].arrival_time <= current_time && processes[i].state != ProcessState::TERMINATED) {
                    if (processes[i].priority < best_priority) {
                        best_priority = processes[i].priority;
                        highest_prio_idx = i;
                    }
                }
            }

            if (highest_prio_idx == -1) {
                gantt.push_back({ current_time, -1 });
                current_time++;
                continue;
            }

            PCB& p = processes[highest_prio_idx];
            p.state = ProcessState::RUNNING;

            if (p.response_time == -1) {
                p.response_time = current_time - p.arrival_time;
                p.start_time = current_time;
            }

            gantt.push_back({ current_time, p.pid });
            p.remaining_time--;
            p.time_in_ready = 0;
            current_time++;

            if (p.remaining_time == 0) {
                p.completion_time = current_time;
                p.turnaround_time = p.completion_time - p.arrival_time;
                p.waiting_time = p.turnaround_time - p.burst_time;
                p.state = ProcessState::TERMINATED;
                completed++;
            }
            else {
                p.state = ProcessState::READY;
            }
        }
    }
};

// Motor de Ejecución
void run_and_report(std::unique_ptr<ISchedulerStrategy> scheduler, const std::vector<PCB>& workload) {
    std::vector<PCB> test_workload = workload;
    std::vector<GanttSlot> gantt;

    scheduler->schedule(test_workload, gantt);

    std::cout << "\n=======================================================\n";
    std::cout << " Algoritmo: " << scheduler->getName() << "\n";
    std::cout << "=======================================================\n";
    std::cout << "PID | Llegada | Rafaga | Fin | Retorno(TAT) | Espera(WT) | Resp(RT)\n";
    std::cout << "----+---------+--------+-----+--------------+------------+---------\n";

    double total_tat = 0, total_wt = 0, total_rt = 0;
    for (const auto& p : test_workload) {
        total_tat += p.turnaround_time;
        total_wt += p.waiting_time;
        total_rt += p.response_time;
        std::cout << std::setw(3) << p.pid << " | "
            << std::setw(7) << p.arrival_time << " | "
            << std::setw(6) << p.burst_time << " | "
            << std::setw(3) << p.completion_time << " | "
            << std::setw(12) << p.turnaround_time << " | "
            << std::setw(10) << p.waiting_time << " | "
            << std::setw(7) << p.response_time << "\n";
    }

    int total_time = static_cast<int>(gantt.size());
    double throughput = total_time > 0 ? static_cast<double>(test_workload.size()) / total_time : 0.0;

    std::cout << "\n--- Metricas Globales ---"
        << "\nPromedio Retorno (TAT): " << (total_tat / test_workload.size())
        << "\nPromedio Espera (WT)  : " << (total_wt / test_workload.size())
        << "\nPromedio Respuesta(RT): " << (total_rt / test_workload.size())
        << "\nThroughput            : " << throughput << " procesos/unidad\n";
}

// Estructura para registrar los resultados de cada algoritmo
struct AlgorithmResult {
    std::string name;
    double avg_tat;
    double avg_wt;
    double avg_rt;
    double throughput;
};

// Función para evaluar y retornar las métricas
AlgorithmResult evaluate_scheduler(std::unique_ptr<ISchedulerStrategy> scheduler, const std::vector<PCB>& workload) {
    std::vector<PCB> test_workload = workload;
    std::vector<GanttSlot> gantt;

    std::string name = scheduler->getName();
    scheduler->schedule(test_workload, gantt);

    double total_tat = 0, total_wt = 0, total_rt = 0;
    for (const auto& p : test_workload) {
        total_tat += p.turnaround_time;
        total_wt += p.waiting_time;
        total_rt += p.response_time;
    }

    int n = static_cast<int>(test_workload.size());
    int total_time = static_cast<int>(gantt.size());
    double tp = total_time > 0 ? static_cast<double>(n) / total_time : 0.0;

    // Imprime reporte individual del algoritmo
    run_and_report(std::move(scheduler), workload);

    return { name, total_tat / n, total_wt / n, total_rt / n, tp };
}

int main() {
    std::vector<PCB> workload;
    int opcion = 0;

    std::cout << "=========================================\n";
    std::cout << " SIMULADOR DE PLANIFICACION DE PROCESOS  \n";
    std::cout << "=========================================\n";
    std::cout << "1. Ingresar procesos Manualmente\n";
    std::cout << "2. Generar procesos Automaticamente (Aleatorio)\n";
    std::cout << "3. Usar datos predeterminados de prueba\n";
    std::cout << "Seleccione una opcion (1-3): ";
    std::cin >> opcion;

    if (opcion == 1) {
        int n;
        std::cout << "¿Cuantos procesos desea ingresar?: ";
        std::cin >> n;

        for (int i = 0; i < n; ++i) {
            int arrival, burst, priority;
            std::cout << "\n--- Proceso P" << (i + 1) << " ---\n";
            std::cout << "Tiempo de Llegada: ";
            std::cin >> arrival;
            std::cout << "Tiempo de Rafaga (Burst): ";
            std::cin >> burst;
            std::cout << "Prioridad (Menor Nro = Mayor Prioridad): ";
            std::cin >> priority;

            workload.emplace_back(i + 1, arrival, burst, priority);
        }
    }
    else if (opcion == 2) {
        int n;
        std::cout << "¿Cuantos procesos desea generar automaticamente?: ";
        std::cin >> n;

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> arrival_dist(0, 5);
        std::uniform_int_distribution<> burst_dist(1, 10);
        std::uniform_int_distribution<> prio_dist(1, 5);

        std::cout << "\nProcesos generados automaticamente:\n";
        std::cout << "PID\tLlegada\tRafaga\tPrioridad\n";
        for (int i = 0; i < n; ++i) {
            int arr = arrival_dist(gen);
            int burst = burst_dist(gen);
            int prio = prio_dist(gen);
            workload.emplace_back(i + 1, arr, burst, prio);
            std::cout << i + 1 << "\t" << arr << "\t" << burst << "\t" << prio << "\n";
        }
    }
    else {
        workload = {
            PCB(1, 0, 5, 2),
            PCB(2, 1, 3, 1),
            PCB(3, 2, 8, 4),
            PCB(4, 3, 6, 3)
        };
        std::cout << "\nCargando datos predeterminados (4 procesos)...\n";
    }

    int q = 2;
    std::cout << "\nIngrese el valor del Quantum para Round Robin (Ej. 2): ";
    std::cin >> q;

    // Guardar resultados para comparación
    std::vector<AlgorithmResult> results;

    // Ejecutar todos los planificadores y guardar sus métricas
    results.push_back(evaluate_scheduler(std::make_unique<FCFSScheduler>(), workload));
    results.push_back(evaluate_scheduler(std::make_unique<SJFNonPreemptive>(), workload));
    results.push_back(evaluate_scheduler(std::make_unique<SRTFScheduler>(), workload));
    results.push_back(evaluate_scheduler(std::make_unique<RoundRobinScheduler>(q), workload));
    results.push_back(evaluate_scheduler(std::make_unique<PriorityAgingScheduler>(false), workload));
    results.push_back(evaluate_scheduler(std::make_unique<PriorityAgingScheduler>(true, 2), workload));

    // =======================================================
    // MÓDULO DE RECOMENDACIÓN INTELIGENTE
    // =======================================================
    auto best_wt = std::min_element(results.begin(), results.end(),
        [](const AlgorithmResult& a, const AlgorithmResult& b) { return a.avg_wt < b.avg_wt; });

    auto best_rt = std::min_element(results.begin(), results.end(),
        [](const AlgorithmResult& a, const AlgorithmResult& b) { return a.avg_rt < b.avg_rt; });

    std::cout << "\n=======================================================\n";
    std::cout << "              RECOMENDACION FINAL DEL SISTEMA          \n";
    std::cout << "=======================================================\n";
    std::cout << "-> Para minimizar el TIEMPO DE ESPERA general:\n";
    std::cout << "   RECOMENDADO: " << best_wt->name << " (Espera Promedio: " << best_wt->avg_wt << " ut)\n\n";

    std::cout << "-> Para la mejor INTERACTIVIDAD (Primer tiempo de respuesta):\n";
    std::cout << "   RECOMENDADO: " << best_rt->name << " (Respuesta Promedio: " << best_rt->avg_rt << " ut)\n\n";

    std::cout << "CONCLUSION TECNICA:\n";
    if (best_wt->name.find("SRTF") != std::string::npos) {
        std::cout << "El algoritmo SRTF es óptimo para este lote porque minimiza el tiempo de espera global.\n";
    }
    else if (best_rt->name.find("Round Robin") != std::string::npos) {
        std::cout << "El algoritmo Round Robin es la mejor elección para interacción inmediata en sistemas multitarea.\n";
    }
    std::cout << "=======================================================\n";

    return 0;
}
// Ejecutar programa: Ctrl + F5 o menú Depurar > Iniciar sin depurar
// Depurar programa: F5 o menú Depurar > Iniciar depuración

// Sugerencias para primeros pasos: 1. Use la ventana del Explorador de soluciones para agregar y administrar archivos
//   2. Use la ventana de Team Explorer para conectar con el control de código fuente
//   3. Use la ventana de salida para ver la salida de compilación y otros mensajes
//   4. Use la ventana Lista de errores para ver los errores
//   5. Vaya a Proyecto > Agregar nuevo elemento para crear nuevos archivos de código, o a Proyecto > Agregar elemento existente para agregar archivos de código existentes al proyecto
//   6. En el futuro, para volver a abrir este proyecto, vaya a Archivo > Abrir > Proyecto y seleccione el archivo .sln
