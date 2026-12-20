#include <iostream>
#include <iomanip>
#include "TQueue.h"      
#include "TJobStream.h"  
#include "TProc.h"       

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    std::setlocale(LC_ALL, "rus");

    try {
        int cycles, size;
        double q1, q2;

        std::cout << "Количество тактов имитации: ";
        std::cin >> cycles;
        std::cout << "Размер очереди: ";
        std::cin >> size;
        std::cout << "Интенсивность потока заданий (0..1): ";
        std::cin >> q1;
        std::cout << "Производительность процессора (0..1): ";
        std::cin >> q2;

        TQueue<int> queue(size);
        TJobStream jobStream(q1);
        TProc proc(q2);

        int total_jobs_generated = 0;
        int rejected_jobs = 0;
        int idle_ticks = 0;
        int ticks_in_work = 0;
        int completed_jobs = 0;

        const bool trace = (cycles <= 10);

        std::cout << "\nНачало имитации...\n";
        if (trace) {
            std::cout << "--- Потактовая трассировка ---\n";
        }

        for (int tick = 0; tick < cycles; ++tick) {
            if (trace) {
                std::cout << "\nТакт " << (tick + 1) << ":\n";
            }

            int newJobId = jobStream.GetNewJob();
            if (newJobId != -1) {
                total_jobs_generated++;
                try {
                    queue.push(newJobId);
                    if (trace)
                        std::cout << "  Сгенерировано задание " << newJobId
                        << " -> в очередь (в очереди: " << queue.getCount() << ")\n";
                }
                catch (const std::out_of_range&) {
                    rejected_jobs++;
                    if (trace)
                        std::cout << "  Сгенерировано задание " << newJobId
                        << " -> ОТКАЗ (очередь переполнена)\n";
                }
            }
            else if (trace) {
                std::cout << "  Новых заданий нет\n";
            }


            if (proc.IsProcBusy()) {
                int done = proc.Update();
                ticks_in_work++;
                if (done) {
                    completed_jobs++;
                    if (trace)
                        std::cout << "  Процессор завершил задание, стал свободен\n";
                }
                else if (trace) {
                    std::cout << "  Процессор продолжает работу над заданием "
                        << proc.GetJobId() << "\n";
                }
            }
            
            if (!proc.IsProcBusy()) {
                if (!queue.isEmpty()) {
                    int jobId = queue.pop();
                    proc.RunNewJob(jobId);
                    if (trace)
                        std::cout << "  Процессор взял из очереди задание " << jobId
                        << " (в очереди осталось: " << queue.getCount() << ")\n";
                }
                else {
                    idle_ticks++;
                    if (trace)
                        std::cout << "  Простой процессора (очередь пуста)\n";
                }
            }
        }

        std::cout << "\n========== ХАРАКТЕРИСТИКИ ИМИТАЦИИ ==========\n";
        std::cout << "Количество тактов имитации:    " << cycles << "\n";
        std::cout << "Размер очереди:                " << size << "\n";
        std::cout << "Интенсивность потока заданий:  " << q1 << "\n";
        std::cout << "Производительность процессора: " << q2 << "\n";

        std::cout << "\n============ РЕЗУЛЬТАТЫ ИМИТАЦИИ ============\n";
        std::cout << "Всего сгенерировано заданий: " << total_jobs_generated << "\n";
        std::cout << "Отказов в обслуживании:      " << rejected_jobs
            << " (" << std::fixed << std::setprecision(2)
            << (total_jobs_generated > 0
                ? (double)rejected_jobs / total_jobs_generated * 100
                : 0.0)
            << "%)\n";
        std::cout << "Тактов простоя процессора:   " << idle_ticks
            << " (" << std::fixed << std::setprecision(2)
            << (cycles > 0 ? (double)idle_ticks / cycles * 100 : 0.0)
            << "%)\n";
        double avg = (completed_jobs > 0)
            ? (double)ticks_in_work / completed_jobs
            : 0.0;
        std::cout << "Среднее время выполнения:    " << avg << " тактов\n";
        std::cout << "Завершено заданий:           " << completed_jobs << "\n";
        std::cout << "============================================\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}