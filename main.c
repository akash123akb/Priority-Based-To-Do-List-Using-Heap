#include <stdio.h>
#include <string.h>

#define MAX_TASKS 100
#define NAME_LEN 100

typedef struct {
    int id;
    char name[NAME_LEN];
    int priority; /* 1 = lowest, 10 = highest */
} Task;

Task heap[MAX_TASKS];
Task completed[MAX_TASKS];
int heapSize = 0;
int completedCount = 0;
int nextId = 1;

void swap(Task *a, Task *b) {
    Task temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[parent].priority >= heap[index].priority)
            break;
        swap(&heap[parent], &heap[index]);
        index = parent;
    }
}

void heapifyDown(int index) {
    while (1) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < heapSize &&
            heap[left].priority > heap[largest].priority)
            largest = left;

        if (right < heapSize &&
            heap[right].priority > heap[largest].priority)
            largest = right;

        if (largest == index)
            break;

        swap(&heap[index], &heap[largest]);
        index = largest;
    }
}

int readInt(const char *prompt, int min, int max) {
    int value;
    int result;
    char buffer[100];

    while (1) {
        printf("%s", prompt);
        if (!fgets(buffer, sizeof(buffer), stdin)) {
            printf("\nInput ended. Exiting.\n");
            return min - 1;
        }
        result = sscanf(buffer, "%d", &value);
        if (result == 1 && value >= min && value <= max)
            return value;
        printf("Please enter a number between %d and %d.\n", min, max);
    }
}

void addTask(void) {
    Task task;

    if (heapSize == MAX_TASKS) {
        printf("\nTask list is full (maximum %d tasks).\n", MAX_TASKS);
        return;
    }

    task.id = nextId++;
    printf("\nEnter task description: ");
    if (!fgets(task.name, sizeof(task.name), stdin)) {
        printf("Unable to read task.\n");
        return;
    }
    task.name[strcspn(task.name, "\n")] = '\0';

    if (task.name[0] == '\0') {
        printf("Task description cannot be empty.\n");
        nextId--;
        return;
    }

    task.priority = readInt("Enter priority (1-10): ", 1, 10);
    if (task.priority < 1) {
        printf("Task was not added.\n");
        nextId--;
        return;
    }

    heap[heapSize] = task;
    heapifyUp(heapSize);
    heapSize++;

    printf("\nTask added successfully. Task ID: %d\n", task.id);
}

void displayPendingTasks(void) {
    int i;

    if (heapSize == 0) {
        printf("\nThere are no pending tasks.\n");
        return;
    }

    printf("\n--------------- PENDING TASKS ---------------\n");
    printf("%-6s %-35s %-10s\n", "ID", "TASK", "PRIORITY");
    for (i = 0; i < heapSize; i++)
        printf("%-6d %-35.35s %-10d\n",
               heap[i].id, heap[i].name, heap[i].priority);
    printf("---------------------------------------------\n");
    printf("Note: The array is in heap order, not fully sorted order.\n");
}

void executeHighestPriorityTask(void) {
    Task task;

    if (heapSize == 0) {
        printf("\nNo pending task is available to execute.\n");
        return;
    }

    if (completedCount == MAX_TASKS) {
        printf("\nCompleted-task history is full. Cannot execute another task.\n");
        return;
    }

    task = heap[0];
    completed[completedCount++] = task;

    heap[0] = heap[heapSize - 1];
    heapSize--;
    if (heapSize > 0)
        heapifyDown(0);

    printf("\nNext task selected:\n");
    printf("ID       : %d\n", task.id);
    printf("Task     : %s\n", task.name);
    printf("Priority : %d\n", task.priority);
    printf("Task moved to completed list.\n");
}

void updatePriority(void) {
    int id, newPriority, i;

    if (heapSize == 0) {
        printf("\nNo pending tasks to update.\n");
        return;
    }

    id = readInt("Enter task ID to update: ", 1, 1000000);
    for (i = 0; i < heapSize; i++)
        if (heap[i].id == id)
            break;

    if (i == heapSize) {
        printf("Task ID %d was not found.\n", id);
        return;
    }

    newPriority = readInt("Enter new priority (1-10): ", 1, 10);
    if (newPriority < 1) {
        printf("Priority was not changed.\n");
        return;
    }

    heap[i].priority = newPriority;
    if (i > 0 && heap[i].priority > heap[(i - 1) / 2].priority)
        heapifyUp(i);
    else
        heapifyDown(i);

    printf("Priority updated successfully.\n");
}

void deleteTask(void) {
    int id, i;

    if (heapSize == 0) {
        printf("\nNo pending tasks to delete.\n");
        return;
    }

    id = readInt("Enter task ID to delete: ", 1, 1000000);
    for (i = 0; i < heapSize; i++)
        if (heap[i].id == id)
            break;

    if (i == heapSize) {
        printf("Task ID %d was not found.\n", id);
        return;
    }

    heap[i] = heap[heapSize - 1];
    heapSize--;

    if (i < heapSize) {
        if (i > 0 && heap[i].priority > heap[(i - 1) / 2].priority)
            heapifyUp(i);
        else
            heapifyDown(i);
    }

    printf("Task deleted successfully.\n");
}

void displayCompletedTasks(void) {
    int i;

    if (completedCount == 0) {
        printf("\nNo tasks have been completed yet.\n");
        return;
    }

    printf("\n-------------- COMPLETED TASKS --------------\n");
    printf("%-6s %-35s %-10s\n", "ID", "TASK", "PRIORITY");
    for (i = 0; i < completedCount; i++)
        printf("%-6d %-35.35s %-10d\n",
               completed[i].id, completed[i].name,
               completed[i].priority);
    printf("---------------------------------------------\n");
}

void displayHeap(void) {
    int i;

    if (heapSize == 0) {
        printf("\nHeap is empty.\n");
        return;
    }

    printf("\nHeap array (priority values):\n");
    for (i = 0; i < heapSize; i++)
        printf("%d ", heap[i].priority);
    printf("\n\nTree levels (top to bottom):\n");

    {
        int levelCount = 1;
        int printed = 0;
        for (i = 0; i < heapSize; i++) {
            printf("%d ", heap[i].priority);
            printed++;
            if (printed == levelCount) {
                printf("\n");
                levelCount *= 2;
                printed = 0;
            }
        }
        if (printed != 0)
            printf("\n");
    }
    printf("The root (first value) is always the maximum priority.\n");
}

void showMenu(void) {
    printf("\n========== PRIORITYFLOW ==========\n");
    printf("1. Add a new task\n");
    printf("2. Display pending tasks\n");
    printf("3. Execute highest-priority task\n");
    printf("4. Update task priority\n");
    printf("5. Delete a pending task\n");
    printf("6. Display heap structure\n");
    printf("7. Display completed tasks\n");
    printf("8. Exit\n");
    printf("==================================\n");
}

int main(void) {
    int choice;

    printf("PriorityFlow - To-Do List Using a Binary Max Heap\n");
    printf("Priority range: 1 (lowest) to 10 (highest)\n");

    do {
        showMenu();
        choice = readInt("Enter your choice (1-8): ", 1, 8);

        switch (choice) {
            case 1: addTask(); break;
            case 2: displayPendingTasks(); break;
            case 3: executeHighestPriorityTask(); break;
            case 4: updatePriority(); break;
            case 5: deleteTask(); break;
            case 6: displayHeap(); break;
            case 7: displayCompletedTasks(); break;
            case 8: printf("\nThank you for using PriorityFlow!\n"); break;
        }
    } while (choice != 8);

    return 0;
}
