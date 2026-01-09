#  ROUND ROBIN (RR) SCHEDULING ALGORITHM 
#  HELPER FUNCTIONS 
def queueUpdation(queue, timer, arrival, n, maxProcessIndex):
    """
    This function adds a new process to the ready queue when it arrives.
    - queue: list representing the ready queue
    - timer: current CPU time
    - arrival: list of arrival times for each process
    - n: total number of processes
    - maxProcessIndex: index of the latest process considered
    """
    zeroIndex = -1
    for i in range(n):
        if queue[i] == 0:
            zeroIndex = i
            break
    if zeroIndex == -1:
        return
    queue[zeroIndex] = maxProcessIndex + 1

def checkNewArrival(timer, arrival, n, maxProcessIndex, queue):
    """
    Check if a new process has arrived at the current time.
    If yes, add it to the ready queue.
    """
    if timer <= arrival[n - 1]:
        newArrival = False
        for j in range(maxProcessIndex + 1, n):
            if arrival[j] <= timer:
                if maxProcessIndex < j:
                    maxProcessIndex = j
                    newArrival = True
        if newArrival:  # If a new process has arrived, update the queue
            queueUpdation(queue, timer, arrival, n, maxProcessIndex)

def queueMaintainence(queue, n):
    """
    After a process is executed for a quantum,
    bring the next process to the front of the queue.
    """
    for i in range(n - 1):
        if queue[i + 1] != 0:
            queue[i], queue[i + 1] = queue[i + 1], queue[i]
#  INPUT SECTION 
print("\nEnter Time Quantum: ", end="")
tq = int(input())
print("Enter the number of processes: ", end="")
n = int(input())
arrival = [0] * n     # Arrival times
burst = [0] * n       # Burst times
wait = [0] * n        # Waiting times
turn = [0] * n        # Turnaround times
queue = [0] * n       # Ready queue
temp_burst = [0] * n  # Copy of burst times
complete = [False] * n  # Marks whether process is finished or not
print("\nEnter Arrival Times:")
for i in range(n):
    arrival[i] = int(input(f"Process P{i+1}: "))
print("\nEnter Burst Times:")
for i in range(n):
    burst[i] = int(input(f"Process P{i+1}: "))
    temp_burst[i] = burst[i]
#  INITIALIZATION 
timer = 0
maxProcessIndex = 0
avgWait, avgTT = 0, 0
for i in range(n):
    complete[i] = False
    queue[i] = 0
while timer < arrival[0]:  # Wait until the first process arrives
    timer += 1
queue[0] = 1               # Add first process to the ready queue
gantt_chart = []           # To store execution sequence for Gantt chart
#  ROUND ROBIN LOGIC 
while True:  # Continue until all processes are completed
    all_done = all(temp == 0 for temp in temp_burst)
    if all_done:
        break
    i = 0
    while i < n and queue[i] != 0:
        ctr = 0
        start_time = timer          # Start time of current process
        process_id = queue[0]       # ID of current process in queue

        while (ctr < tq) and (temp_burst[queue[0] - 1] > 0):  # Execute current process for a time quantum or until it finishes
            temp_burst[queue[0] - 1] -= 1
            timer += 1
            ctr += 1
            checkNewArrival(timer, arrival, n, maxProcessIndex, queue)
        gantt_chart.append((f"P{process_id}", start_time, timer))  # Record for Gantt chart

        if (temp_burst[queue[0] - 1] == 0) and (not complete[queue[0] - 1]):   # If the process has finished, update turnaround and mark complete
            turn[queue[0] - 1] = timer
            complete[queue[0] - 1] = True

        idle = all((queue[k] == 0 or complete[queue[k] - 1]) for k in range(n))   # Check if CPU is idle
        if idle:
            timer += 1
            checkNewArrival(timer, arrival, n, maxProcessIndex, queue)
        queueMaintainence(queue, n)  # Maintain the correct order of the queue
        i += 1
#  CALCULATE RESULTS 
for i in range(n):
    turn[i] = turn[i] - arrival[i]
    wait[i] = turn[i] - burst[i]
    avgWait += wait[i]
    avgTT += turn[i]
avgWait //= n
avgTT //= n
#  OUTPUT RESULTS 
print("\n===== FINAL RESULTS =====")
print("Process\tArrival\tBurst\tWait\tTurnaround")
for i in range(n):
    print(f"P{i+1}\t{arrival[i]}\t{burst[i]}\t{wait[i]}\t{turn[i]}")
print(f"\nAverage Waiting Time: {avgWait}")
print(f"Average Turnaround Time: {avgTT}")
#  GANTT CHART 
print("\n===== GANTT CHART =====")
slot_width = 5
for p, start, end in gantt_chart:
    print("|" + f" {p} ".center(slot_width - 1), end="")
print("|")
print("0".ljust(slot_width), end="")
for p, start, end in gantt_chart:
    print(f"{end}".ljust(slot_width), end="")
print()

