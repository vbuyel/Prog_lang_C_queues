// + (активный)
// b (ввод)
// 0 (ожидание)

// |1|
// |2|3|4|
// |5|6|

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "queueOperations.h"

#define len(arr) (sizeof(arr) / sizeof(arr[0]))
#define NUM_PU 6
#define PU_VALUES 9
#define NUM_LEVELS 3

struct currArray {
    int size;
    char *array;
};

typedef struct {
    int level;
    int indexInLevel;
} placeInQueue;

struct {
    unsigned int y:1;
    unsigned m:1;
    int k:2;
} stat;

struct placeInQueue findPlaceInQueue(node queuePU, int sizeEachLevel[NUM_LEVELS], int pu) {
    placeInQueue result;
    result.level = 0;
    result.indexInLevel = 0;

    for (int i = 0; i < NUM_LEVELS; i++) {
        for (int j = 0; j < sizeEachLevel[i]; j++) {
            if (queuePU.currLevel->array[j] - 1 == pu) {
                result.level = i;
                result.indexInLevel = j;
            }
        }
    }

    return result;
}

// Выбор ЦП перед операциями
int chooseCentralPross(node *queuePU,
                       int queueGeneralFunc[NUM_PU][PU_VALUES],
                       struct currArray *queueSelectFunc[NUM_PU],
                       int prevPU,
                       int CONST_TACT_TIME,
                       struct placeInQueue currIndexes,
                       int sizeEachLevel[NUM_LEVELS]) {

    int i = (currIndexes.indexInLevel + 1) * (currIndexes.indexInLevel + 1 < sizeEachLevel[currIndexes.level]);
    int k = currIndexes.level * (i != 0);
    
    node* queueStartPos = queuePU;
    backToStart(&queueStartPos);
    
    if (k == 0) {
        backToStart(&queuePU);
    }

    int newPU = queuePU->currLevel->array[i] - 1;

    int minQueueSize = queueSelectFunc[0]->size;
    for (int j = 0; j < NUM_PU; j++) {
        if (minQueueSize > queueSelectFunc[j]->size) {
            minQueueSize = queueSelectFunc[j]->size;
        }
    }

    // При необходимости выбираем другой ЦП
    while (queueGeneralFunc[newPU][PU_VALUES - 1] == 0 || queueSelectFunc[newPU]->size > minQueueSize) {

        if (queueGeneralFunc[newPU][PU_VALUES - 1] == 0 && queueSelectFunc[newPU]->size == minQueueSize) {
            queueSelectFunc[newPU]->size += CONST_TACT_TIME;
            queueSelectFunc[newPU]->array = realloc(queueSelectFunc[newPU]->array, queueSelectFunc[newPU]->size * sizeof(char));
            for (int j = 0; j < CONST_TACT_TIME; j++) {
                queueSelectFunc[newPU]->array[queueSelectFunc[newPU]->size - CONST_TACT_TIME + j] = '0';
            }
        }

        i = (i + 1) * (i + 1 < sizeEachLevel[k]);
        k = (k + (i == 0)) * (k + (i == 0) < NUM_LEVELS);
        queuePU = queueStartPos;

        for (int l = 0; l < k; l++) {
            queuePU = queuePU->next;
        }

        if (i == sizeEachLevel[k] - 1) {
            minQueueSize = queueSelectFunc[0]->size;
            for (int j = 0; j < NUM_PU; j++) {
                if (minQueueSize > queueSelectFunc[j]->size) {
                    minQueueSize = queueSelectFunc[j]->size;
                }
            }
        }

        newPU = queuePU->currLevel->array[i] - 1;
    }

    return newPU; // от 0 до (Длина - 1)
}

int main(void) {
    int queueTactValue[] = {0, 0, 0, 0, 0, 0};
    int queueGeneral[NUM_PU][PU_VALUES] = {
        {3, 2, 1, 5, 4, 3, 5, 6, 8},
        {9, 2, 9, 4, 6, 8, 5, 7, 4},
        {5, 6, 9, 7, 7, 4, 3, 2, 1},
        {1, 2, 3, 3, 4, 6, 8, 9, 7},
        {5, 6, 4, 3, 5, 4, 3, 7, 9},
        {9, 6, 8, 2, 7, 1, 9, 7, 4}
    };

    struct currArray *queueSelect[len(queueGeneral)];
    for (int i = 0; i < len(queueGeneral); i++) {
        queueSelect[i] = malloc(sizeof(struct currArray));
        queueSelect[i]->size = 0;
    }

    // Схема (по заданию)
    int sizeEachLevel[] = {1, 3, 2};
    int *indexArraySeq[NUM_LEVELS];
    indexArraySeq[0] = malloc(sizeof(int)); // Первый уровень
    indexArraySeq[0][0] = 1;
    indexArraySeq[1] = malloc(3*sizeof(int)); // Второй уровень
    indexArraySeq[1][0] = 2;
    indexArraySeq[1][1] = 3;
    indexArraySeq[1][2] = 4;
    indexArraySeq[2] = malloc(2*sizeof(int)); // Третий уровень
    indexArraySeq[2][0] = 5;
    indexArraySeq[2][1] = 6;

    node* queuePU = creatingQueue();

    for (int i = 0; i < NUM_LEVELS; i++) {
        queuePU = enQueue(queuePU, indexArraySeq[i], sizeEachLevel[i]);
    }

    // for (int i = 0; i < NUM_LEVELS; i++) {
    //     enQueue(queuePU, indexArraySeq[i], sizeEachLevel[i] - 1, i);
    // }
    toTail(&queuePU);

    // Берём поcледний ЦП из схемы
    int queueIndex = queuePU->currLevel->array[sizeEachLevel[NUM_LEVELS - 1] - 1]; //indexArraySeq[NUM_LEVELS - 1][sizeEachLevel[NUM_LEVELS - 1] - 1] - 1;

    int timePerTact; // от 1 до 10
    int timePerInput; // от 0 до 10

    printf("Введите количество действий в такте (от 1 до 10): ");
    scanf("%d", &timePerTact);
    assert((timePerTact > 0 && timePerTact < 11) && "Что-то пошло не так...");

    // timePerTact = 1;
    // timePerInput = 2;

    printf("Введите время ввода (от 0 до 10): ");
    scanf("%d", &timePerInput);
    assert((timePerInput > -1 && timePerInput < 11) && "Что-то пошло не так...");

    printf("\n");

    int sumLastElem = 1;
    int queueSizeMin = 0;
    int isWaiting = 0;
    struct placeInQueue currIndexes;

    // Работает, пока не пройдут все ЦП
    while (sumLastElem > 0) {
        // Выбираем ЦП
        currIndexes = findPlaceInQueue(*queuePU, sizeEachLevel, queueIndex);
        queueIndex = chooseCentralPross(queuePU, queueGeneral, queueSelect, queueIndex, timePerTact, currIndexes, sizeEachLevel);
        
        int i = 0;
        int valueSave = queueTactValue[queueIndex];

        // Проход по 1-му такту (3 действия)
        while (queueGeneral[queueIndex][len(queueGeneral[queueIndex]) - 1] != 0 && i < timePerTact) {
            // Отнимаем по 1 с очереди
            queueGeneral[queueIndex][queueTactValue[queueIndex]]--;
            // Смещаемся к следующему числу
            int tempValue = (queueGeneral[queueIndex][queueTactValue[queueIndex]] == 0);
            valueSave += tempValue;

            // Добавляем + (активный)
            queueSelect[queueIndex]->size += 1;
            queueSelect[queueIndex]->array = realloc(queueSelect[queueIndex]->array, queueSelect[queueIndex]->size * sizeof(char));
            queueSelect[queueIndex]->array[queueSelect[queueIndex]->size - 1] = '+';

            if (queueGeneral[queueIndex][queueTactValue[queueIndex]] == 0) {

                if (queueGeneral[queueIndex][len(queueGeneral[queueIndex]) - 1] > 0) {
                    // Добавляем ВВОД (от 0 до 10) раз если это не последнее значение
                    queueSelect[queueIndex]->size += timePerInput;
                    queueSelect[queueIndex]->array = realloc(queueSelect[queueIndex]->array, queueSelect[queueIndex]->size * sizeof(char));
                    for (int j = 0; j < timePerInput; j++) {
                        queueSelect[queueIndex]->array[queueSelect[queueIndex]->size - timePerInput + j] = 'b';
                    }
                    isWaiting = 0;
                }

                // Добавляем O (ожидание) пока не SIZE % TACT_VALUE = 0
                int tempValue = timePerTact - queueSelect[queueIndex]->size % timePerTact;
                // Проверка на лишнее добавление ожидания
                tempValue = tempValue * (tempValue != timePerTact);

                queueSelect[queueIndex]->size += tempValue;
                queueSelect[queueIndex]->array = realloc(queueSelect[queueIndex]->array, queueSelect[queueIndex]->size * sizeof(char));
                for (int j = 0; j < tempValue; j++) {
                    queueSelect[queueIndex]->array[queueSelect[queueIndex]->size - tempValue + j] = '0';
                }

                i = timePerTact;
            }

            i++;
        }
        
        // Обновляем индекс
        queueTactValue[queueIndex] = valueSave;

        // Проверка на проход каждого ЦП
        sumLastElem = 0;
        queueSizeMin = queueSelect[0]->size;
        for (int i = 0; i < len(queueSelect); i++) {
            sumLastElem += queueGeneral[i][len(queueGeneral[i]) - 1];

            if (queueSizeMin > queueSelect[i]->size) {
                queueSizeMin = queueSelect[i]->size;
            }
        }

        // Добавляем O (ожидание) к текущему ЦП, если работа приостановлена
        if (queueGeneral[queueIndex][queueTactValue[queueIndex]] != 0 && queueTactValue[queueIndex] < len(queueGeneral[queueIndex]) && 0 != queueGeneral[queueIndex][NUM_PU - 2]) {
            queueSelect[queueIndex]->size += timePerTact;
            queueSelect[queueIndex]->array = realloc(queueSelect[queueIndex]->array, queueSelect[queueIndex]->size * sizeof(char));
            for (int j = 0; j < timePerTact; j++) {
                queueSelect[queueIndex]->array[queueSelect[queueIndex]->size - timePerTact + j] = '0';
            }

            isWaiting = 1;
        }

        // Добавляем O (ожидание) к остальным ЦП
        for (int j = 0; j < len(queueSelect) && 0 != queueGeneral[queueIndex][NUM_PU - 2]; j++) {
            if (queueSelect[j]->size == queueSizeMin && queueSelect[j]->size < queueSelect[queueIndex]->size - timePerTact * isWaiting) {
                int amountWaits = timePerTact - queueSelect[j]->size % timePerTact;

                queueSelect[j]->size += amountWaits;
                queueSelect[j]->array = realloc(queueSelect[j]->array, queueSelect[j]->size * sizeof(char));

                for (int k = 0; k < amountWaits; k++) {
                    queueSelect[j]->array[queueSelect[j]->size - amountWaits + k] = '0';
                }
            }
        }
    }

    // Считаем общее время при ожидании/вводе всех ЦП
    int timeWait = 0;
    for (int i = 0; i < queueSelect[0]->size; i++) {
        int count = 0;
        for (int j = 0; j < len(queueSelect); j++) {
            count += (queueSelect[j]->array[i] == '0' || queueSelect[j]->array[i] == 'b');
        }

        timeWait += (count == len(queueSelect));
    }

    // Визуал
    printf("Действий в такте   Время ввода   ->     КПД   Количество простоев\n");
    printf("%16d", timePerTact);
    printf("%14d", timePerInput);
    printf("       %.2f%%", ((queueSelect[0]->size - timeWait) / (double)queueSelect[0]->size) * 100);
    printf("%22d\n", timeWait);

    // Освобождаем память
    for (int i = 0; i < len(queueSelect); i++) {
        free(queueSelect[i]->array);
        free(queueSelect[i]);
    }
    for (int i = 0; i < NUM_LEVELS; i++) {
        free(indexArraySeq[i]);
    }
    freeQueue(queuePU);

    return 0;
}
