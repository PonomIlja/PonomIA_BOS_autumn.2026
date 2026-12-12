Лабораторная работа №3

Содержание:
[Шаблон задач](#шаблон)
[2.1](#21-мониторинг-процессов)
[2.2](#22-управление-заданиями-сигналами-и-приоритетами)
[2.3](#23-файловые-дескрипторы-и-каналы)
[2.4](#24-программное-управление-процессами)
[2.5](#25-реализация-системных-утилит)


## Шаблон:
номер задания
текста задания                    |  или  | названия файлов с программами
строки команд... //комментарии    |       |


## 2.1 Мониторинг процессов

2.1.1 Определите PID и PPID текущей оболочки Bash, UID пользователя и имя
управляющего терминала. Сопоставьте полученные значения с результатами команды ps.
Определите, какой процесс является родительским для вашей оболочки.
ilia@test:~$ echo $$     //9969
ilia@test:~$ echo $PPID  //9956
ilia@test:~$ id -u       //1001
ilia@test:~$ tty         // /dev/pts/0

2.1.2 Выведите список всех работающих процессов в стандартном формате и в формате
BSD средствами ps. Для трех выбранных процессов определите PID, PPID, пользователя,
состояние и исполняемую команду. Сравните состав полей в полученных выводах.
ilia@test:~$ ps -ef
ilia@test:~$ ps aux
    //systemd (имя в comm=/sbin/init), pid=1
    //systemd, pid=1668
    //gnome-terminal-, 9956
ilia@test:~$ ps -o pid,ppid,user,stat,comm -p 1,1668,9956
    //1       0     root     Ss   systemd
    //1668       1 ilia     Ss   systemd
    //9956    1668 ilia     Ssl  gnome-terminal-

2.1.3 Отобразите дерево процессов. Найдите процесс с PID 1 и текущую оболочку,
проследите цепочку их родительских процессов. Определите, как отображаются дочерние
процессы в древовидном представлении.
ilia@test:~$ pstree -puh

2.1.4 Запустите от имени обычного пользователя команду sleep на 120 секунд. Найдите ее
PID с помощью pgrep и подтвердите результат с помощью ps. Убедитесь, что найденный
процесс действительно принадлежит вам, и определите его PPID.
ilia@test:~$ sleep 120 &
ilia@test:~$ pgrep -x sleep     // 11370
ilia@test:~$ ps -o pid,ppid,user,comm -p 11370

2.1.5 Наблюдайте за процессом из предыдущего задания с помощью top и ps. Сравните
сведения, выводимые в режиме периодического обновления и в виде разового снимка.
Завершите тестовый процесс после наблюдений.
ilia@test:~$ sleep 120 &    //& - отправка процесса в фоновый режим
ilia@test:~$ top -p ... // каждые 5 секунд обновляет инфу
ilia@test:~$ ps -p ... -o pid,ppid,user,stat,%cpu,%mem,etime,time,args

2.1.6 Изучите файлы /proc/<PID>/status и /proc/<PID>/cmdline для одного из собственных
работающих процессов. Определите его имя, PID, PPID, состояние, UID, число потоков и
аргументы запуска. Объясните, каким способом разделяются аргументы в cmdline.
//рассмотрим текущую оболочку:
ilia@test:~$ echo $$ //9969
ilia@test:~$ more /proc/9969/status
    //Name:	bash, State:	S (sleeping), Tgid:	9969, Pid:	9969, PPid:	9956, (Tgid - идентификатор группы потоков, который для пользовательских программ соответствует PID)
    //Uid:	1001	1001	1001	1001 (это реальный, эффективный, сохранённый и filesystem UID )
ilia@test:~$ more /proc/9969/cmdline
    //Содержит аргументы командной строки процесса, но не в текстовом виде с пробелами, а как последовательность C-строк, разделённых нулевыми байтами
    //у bash нет аргументов, кроме имени файла - bash^@
//Пример с аргументами
ilia@test:~$ sleep 120 &
    //[1] 13759
ilia@test:~$ cat -A /proc/13759/cmdline     //sleep^@120^@

2.1.7 Сравните поведение ссылки /proc/self и каталога /proc/$$ при обращении к ним из
Bash через внешнюю команду. Определите, какой процесс соответствует /proc/self в
каждом случае, и объясните полученные различия.
ilia@test:~$ ls -l /proc/self
    //lrwxrwxrwx 1 root root 0 Nov 14 00:41 /proc/self -> 13943 //указывает на Процесс ls
ilia@test:~$ ls -l /proc/$$ // = 9969

2.1.8 Изучите ссылки /proc/<PID>/exe и /proc/<PID>/cwd для собственного работающего
процесса. Определите исполняемый файл и рабочий каталог. Сравните эту информацию с
полями, полученными с помощью ps.
ilia@test:/tmp$ sleep 400 &
    //[1] 14398
ilia@test:~$ ls -l /proc/14398/exe
    //lrwxrwxrwx 1 ilia ilia 0 Dec  4 23:19 /proc/14398/exe -> /usr/bin/sleep
ilia@test:~$ ls -l /proc/14398/cwd
    //lrwxrwxrwx 1 ilia ilia 0 Dec  4 23:19 /proc/14398/cwd -> /tmp
ilia@test:~$ ps -p 14398 -o pid,comm,cwd
    PID COMMAND         CWD
  14398 sleep           -


2.1.9 Отобразите потоки выбранного процесса с помощью ps и сравните идентификаторы
PID и TID. Найдите число потоков в /proc/<PID>/status и объясните соотношение процесса
и потока.
ilia@test:~$ ps -L -p 1875 -o pid,tid,comm,stat,psr
    PID     TID COMMAND         STAT PSR
   1875    1875 gnome-shell     Ssl    1
   1875    1900 pool-spawner    Ssl    1
   1875    1901 gmain           Ssl    3
   1875    1903 gdbus           Ssl    5
   1875    1904 dconf worker    Ssl    2
   1875    1905 JS Helper       Ssl    4
   1875    1906 JS Helper       Ssl    2
   1875    1907 JS Helper       Ssl    2
   1875    1908 JS Helper       Ssl    1
   1875    1909 JS Helper       Ssl    5
   1875    1910 JS Helper       Ssl    0
   1875    1911 JS Helper       Ssl    4
   1875    1912 JS Helper       Ssl    4
   1875    1944 KMS thread      Ssl    0
   1875    1951 gnome-shell     Ssl    5
   1875    2787 pw-data-loop    Ssl    1
   1875    2843 gnome-shell     Ssl    1    
   1875   14643 pool-gnome-shel Ssl    3    //18 потоков
ilia@test:~$ grep -E '^(Name|Pid|Tgid|Threads):' /proc/1875/status
Name:	gnome-shell
Tgid:	1875
Pid:	1875
Threads:	18

В Linux нет отдельной сущности «процесс» и «поток» на уровне ядра — есть единая задача (task_struct). Различие условное:

    Поток — задача, которая разделяет с другими задачами группы адресное пространство, таблицу файлов, обработчики сигналов и т.д.

    Процесс — задача, которая не разделяет эти ресурсы с другими.

    Группа потоков (thread group) — набор задач с общим tgid. То, что userspace называет «процессом», ядро видит как группу потоков с общим tgid. То, что userspace называет «потоком», ядро видит как отдельную задачу с уникальным pid (= TID) внутри группы.

2.1.10 Запустите длительно работающий пользовательский процесс. Изучите содержимое
файла /proc/<PID>/maps. Определите области виртуального адресного пространства,
соответствующие исполняемому коду программы, используемым библиотекам, куче и
стеку. Для нескольких областей определите диапазоны адресов и разрешенные операции
доступа. Сопоставьте полученные сведения с параметрами VmSize и VmRSS в
/proc/<PID>/status. Объясните различие между виртуальной и резидентной памятью
процесса.
ilia@test:~$ sleep 3600 & 
    //[1] 15032
ilia@test:~$ cat /proc/15032/maps
5745caf81000-5745caf83000 r--p 00000000 08:02 664121                     /usr/bin/sleep
5745caf83000-5745caf87000 r-xp 00002000 08:02 664121                     /usr/bin/sleep
5745caf87000-5745caf88000 r--p 00006000 08:02 664121                     /usr/bin/sleep
5745caf88000-5745caf89000 r--p 00007000 08:02 664121                     /usr/bin/sleep
5745caf89000-5745caf8a000 rw-p 00008000 08:02 664121                     /usr/bin/sleep
5745eeef1000-5745eef12000 rw-p 00000000 00:00 0                          [heap]
7c29dd400000-7c29dd975000 r--p 00000000 08:02 657213                     /usr/lib/locale/locale-archive
7c29dda00000-7c29dda28000 r--p 00000000 08:02 683416                     /usr/lib/x86_64-linux-gnu/libc.so.6
7c29dda28000-7c29ddbb1000 r-xp 00028000 08:02 683416                     /usr/lib/x86_64-linux-gnu/libc.so.6
7c29ddbb1000-7c29ddc00000 r--p 001b1000 08:02 683416                     /usr/lib/x86_64-linux-gnu/libc.so.6
7c29ddc00000-7c29ddc04000 r--p 001ff000 08:02 683416                     /usr/lib/x86_64-linux-gnu/libc.so.6
7c29ddc04000-7c29ddc06000 rw-p 00203000 08:02 683416                     /usr/lib/x86_64-linux-gnu/libc.so.6
7c29ddc06000-7c29ddc13000 rw-p 00000000 00:00 0 
7c29ddc2b000-7c29ddc2e000 rw-p 00000000 00:00 0 
7c29ddc3e000-7c29ddc3f000 r--p 00000000 08:02 659509                     /usr/share/locale-langpack/en/LC_MESSAGES/coreutils.mo
7c29ddc3f000-7c29ddc41000 rw-p 00000000 00:00 0 
7c29ddc41000-7c29ddc42000 r--p 00000000 08:02 683364                     /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
7c29ddc42000-7c29ddc6d000 r-xp 00001000 08:02 683364                     /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
7c29ddc6d000-7c29ddc77000 r--p 0002c000 08:02 683364                     /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
7c29ddc77000-7c29ddc79000 r--p 00036000 08:02 683364                     /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
7c29ddc79000-7c29ddc7b000 rw-p 00038000 08:02 683364                     /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
7ffc0bab8000-7ffc0bad9000 rw-p 00000000 00:00 0                          [stack]
7ffc0bbb5000-7ffc0bbb9000 r--p 00000000 00:00 0                          [vvar]
7ffc0bbb9000-7ffc0bbbb000 r-xp 00000000 00:00 0                          [vdso]
ffffffffff600000-ffffffffff601000 --xp 00000000 00:00 0                  [vsyscall]
ilia@test:~$ grep -E '^(Name|VmSize|VmRSS):' /proc/15032/status
Name:	sleep
VmSize:	    8292 kB     // Общий размер виртуального адресного пространства.
VmRSS:	    2040 kB     //Resident Set Size — размер памяти, которая в данный момент физически находится в оперативной памяти (RAM).


2.1.11 Найдите среди работающих процессов несколько потоков ядра Linux и сравните их
с обычными пользовательскими процессами. Определите PID, PPID, владельца, состояние
и имя каждого выбранного процесса. Исследуйте доступность файлов /proc/<PID>/exe,
/proc/<PID>/cmdline и /proc/<PID>/maps для процессов обеих категорий. Объясните
обнаруженные различия с точки зрения наличия пользовательского адресного
пространства.
ilia@test:~$ ps -ef | awk '$3 == 2 {print $2, $3, $1, $8, $9}'  //обычно имена потоков ядра заключены в квадратные скобки, а PPid равен 2 | флаг -е: вывести все процессы
    //3 2 root [pool_workqueue_release] 
    //4 2 root [kworker/R-rcu_g] 
    //....
//Рассмотрим потоки ядра 3 и 12:
ilia@test:~$ ls -l /proc/3/{exe,cmdline,maps}
    //ls: cannot read symbolic link '/proc/3/exe': Permission denied
    //-r--r--r-- 1 root root 0 Nov 14 00:41 /proc/3/cmdline
    //lrwxrwxrwx 1 root root 0 Nov 14 08:47 /proc/3/exe
    //-r--r--r-- 1 root root 0 Dec  5 15:20 /proc/3/maps
ilia@test:~$ ls -l /proc/12/{exe,cmdline,maps}
    //ls: cannot read symbolic link '/proc/12/exe': Permission denied
    //-r--r--r-- 1 root root 0 Nov 14 00:41 /proc/12/cmdline
    //lrwxrwxrwx 1 root root 0 Nov 14 08:47 /proc/12/exe
    //-r--r--r-- 1 root root 0 Dec  5 15:28 /proc/12/maps
        //символическая ссылка существует, но не имеет цели, поскольку поток ядра не имеет соответствующего исполняемого файла в файловой системе 
//пользовательский процесс - bash, 9969
ilia@test:~$ ls -l /proc/9969/{exe,cmdline,maps}
    //-r--r--r-- 1 ilia ilia 0 Nov 28 14:52 /proc/9969/cmdline
    //lrwxrwxrwx 1 ilia ilia 0 Nov 28 15:43 /proc/9969/exe -> /usr/bin/bash
    //-r--r--r-- 1 ilia ilia 0 Dec  4 22:13 /proc/9969/maps

//Потоки ядра не имеют собственного пользовательского адресного пространства (представленное mm_struct).
Потоки ядра: это специальные процессы, созданные непосредственно ядром (kernel_thread) для выполнения фоновых задач (например, обработки прерываний, синхронизации дисков). Они работают в адресном пространстве ядра и совместно используют глобальные данные и код ядра. Ядро не выделяет им отдельного пользовательского адресного пространства (их mm равен NULL). Поскольку нет пользовательского адресного пространства:

    Нет файла исполняемой программы, на который можно было бы сослаться, поэтому exe не имеет цели.

    Нет параметров командной строки, переданных из пользовательского пространства, поэтому cmdline пуст.

    Нет таблицы отображения пользовательской памяти, поэтому maps пуст или нечитаем.


## 2.2. Управление заданиями, сигналами и приоритетами

2.2.1 В первом окне терминала запустите длительно выполняющуюся команду sleep в
основном режиме. Приостановите ее с клавиатуры, изучите список заданий (jobs) Bash и
определите состояние процесса средствами ps.
ilia@test:~$ sleep 3600
^Z                          //SIGTSTP
[1]+  Stopped                 sleep 3600
ilia@test:~$ jobs -l
[1]+ 17103 Stopped                 sleep 3600
ilia@test:~$ ps -p 17103 -o pid,stat,comm
    PID STAT COMMAND
  17103 T    sleep



2.2.2 Продолжите выполнение остановленного задания в фоновом режиме, затем
переведите его в основной режим и завершите с клавиатуры. После каждой операции
проверяйте состояние задания и наличие процесса в системе.
ilia@test:~$ bg
[1]+ sleep 3600 &
ilia@test:~$ jobs -l
[1]+ 17103 Running                 sleep 3600 &
ilia@test:~$ 
ilia@test:~$ fg %1
sleep 3600
    //из второго терминала, т.к. первый занят процессом:
ilia@test:~$ jobs -l
ilia@test:~$ ps -p 17103 -o pid,stat,comm
    PID STAT COMMAND
  17103 S+   sleep
^C                              //SIGINT
ilia@test:~$ jobs
ilia@test:~$ ps -p 17103 -o pid,stat,comm
    PID STAT COMMAND
ilia@test:~$ 


2.2.3 Запустите два фоновых задания оболочки, каждое из которых раз в секунду
дописывает в общий тестовый файл свою метку (A или B) и идентификатор процесса. Из
другого терминала наблюдайте за изменением файла. Определите PID обоих заданий.
// Задание A
bash -c 'while true; do echo "A $$ $(date +%T)" >> /tmp/test_shared.log; sleep 1; done' &
// Задание B
bash -c 'while true; do echo "B $$ $(date +%T)" >> /tmp/test_shared.log; sleep 1; done' &

ilia@test:~$ bash -c 'while true; do echo "A $$ $(date +%T)" >> /tmp/test_shared.log; sleep 1; done' &
[1] 17328
ilia@test:~$ bash -c 'while true; do echo "B $$ $(date +%T)" >> /tmp/test_shared.log; sleep 1; done' &
[2] 17359
    //в новом окне
ilia@test:~$ ps -o pid,ppid,stat,cmd -p 17328,17359
    PID    PPID STAT CMD
  17328    9969 S    bash -c while true; do echo "A $$ $(date +%T)" >> /tmp/test
  17359    9969 S    bash -c while true; do echo "B $$ $(date +%T)" >> /tmp/test
ilia@test:~$ tail -f /tmp/test_shared.log
B 17359 16:57:13
A 17328 16:57:13
//и продолжает выписывать...


2.2.4 Передайте одному из фоновых заданий сигнал SIGSTOP. Убедитесь, что оно
перестало дописывать данные, а второе продолжает работать. Сравните состояния обоих
процессов средствами ps.
ilia@test:~$ kill -STOP %2
//вывод в 2-м окне:
B 17359 16:58:44
A 17328 16:58:45
B 17359 16:58:45
A 17328 16:58:46
A 17328 16:58:47
A 17328 16:58:48
A 17328 16:58:49
ilia@test:~$ ps -p 17328,17359 -o pid,ppid,stat,cmd
    PID    PPID STAT CMD
  17328    9969 S    bash -c while true; do echo "A $$ $(date +%T)" >> /tmp/test_shared.log; sleep 1; d
  17359    9969 T    bash -c while true; do echo "B $$ $(date +%T)" >> /tmp/test_shared.log; sleep 1; d

[2]+  Stopped                 bash -c 'while true; do echo "B $$ $(date +%T)" >> /tmp/test_shared.log; sleep 1; done'


2.2.5 Возобновите выполнение остановленного задания сигналом SIGCONT. Затем
поочередно завершите оба задания сигналом SIGTERM. Проверьте, остались ли они в
списке процессов и заданий оболочки.
ilia@test:~$ kill -CONT %2
ilia@test:~$ ps -p 17328,17359 -o pid,ppid,stat,cmd
    PID    PPID STAT CMD
  17328    9969 S    bash -c while true; do echo "A $$ $(date +%T)" >> /tmp/test_shared.log; sleep 1; d
  17359    9969 S    bash -c while true; do echo "B $$ $(date +%T)" >> /tmp/test_shared.log; sleep 1; d
ilia@test:~$ kill -TERM %1
ilia@test:~$ kill -TERM %2
[1]-  Terminated              bash -c 'while true; do echo "A $$ $(date +%T)" >> /tmp/test_shared.log; sleep 1; done'
ilia@test:~$ 
[2]+  Terminated              bash -c 'while true; do echo "B $$ $(date +%T)" >> /tmp/test_shared.log; sleep 1; done'
ilia@test:~$ jobs -l
ilia@test:~$ ps -p 17328,17359 -o pid,ppid,stat,cmd
    PID    PPID STAT CMD
//их нет в списках процессов и задач


2.2.6 Запустите тестовый процесс в основном режиме во втором окне терминала. Прервите
его сигналом SIGINT из первого окна. Повторите опыт, используя сочетание Ctrl+C в
управляющем терминале. Сравните способы доставки сигнала и результат завершения.
ilia@test:~$ sleep 3600
//во втором окне
ilia@test:~$ ps -ef | grep '[s]leep 3600'
ilia       19491   17587  0 17:19 pts/1    00:00:00 sleep 3600
ilia@test:~$ kill -INT 19491
ilia@test:~$ ps -ef | grep '[s]leep 3600'
//второе окно освободилось

//второй эксперимент
ilia@test:~$ sleep 3600     //окно 2

ilia@test:~$ ps -ef | grep '[s]leep 3600'           //окно 1
ilia       19505   17587  0 17:23 pts/1    00:00:00 sleep 3600

^C
ilia@test:~$        //окно 2

ilia@test:~$ ps -ef | grep '[s]leep 3600'
ilia@test:~$                                //окно 1

//Ctrl+C — «аппаратно-терминальная» доставка: нажатие клавиши → драйвер tty → сигнал всей группе переднего плана. Именно поэтому Ctrl+C не сработает для процесса, запущенного в фоне (&) или в другом терминале: такой процесс не входит в группу переднего плана данного tty
//kill -INT — точечная, «программная» доставка конкретному PID, независимо от того, какой терминал является управляющим.


2.2.7 Создайте сценарий Bash, который периодически записывает строку в журнал и
содержит обработчики SIGINT, SIGTERM и действие при выходе EXIT. Передавайте
сигналы из другого терминала и определите, какие обработчики выполняются. Повторите
эксперимент с SIGKILL. Объясните, почему его нельзя перехватить и почему EXIT не
является обычным сигналом.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./227_signals_script.sh 
ilia@test:~$ tail -f /tmp/227_signal_test.log
18:21:12 [WORK] тик
18:21:14 [WORK] тик
18:21:16 [WORK] тик
...
ilia@test:~$ pgrep -f 227_signals_script.sh
19845
ilia@test:~$ kill -INT 19845
ilia@test:~$ tail -f /tmp/227_signal_test.log
...
18:23:36 [TRAP] SIGINT получен, завершаюсь
18:23:36 [TRAP] EXIT выполняется (код 0)
    //ЗАНОВО
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./227_signals_script.sh
ilia@test:~$ pgrep -f 227_signals_script.sh
20062
ilia@test:~$ kill -TERM 20062
ilia@test:~$ tail -f /tmp/227_signal_test.log
...
18:26:17 [TRAP] SIGTERM получен, завершаюсь
18:26:17 [TRAP] EXIT выполняется (код 0)
    //ЗАНОВО
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./227_signals_script.sh 
ilia@test:~$ pgrep -f 227_signals_script.sh
20145
ilia@test:~$ kill -KILL 20145
ilia@test:~$ tail -f /tmp/227_signal_test.log
...
18:31:03 [WORK] тик
18:31:05 [WORK] тик         //обработка KILL ни к чему не привела
ilia@test:~$ ps -o pid,stat,cmd -p 20145
    PID STAT CMD

//SIGKILL (номер 9) и SIGSTOP (номер 19) — единственные два сигнала, для которых ядро жёстко запрещает установку обработчика. Причина — гарантия управляемости системы:

    Если бы процесс мог перехватить SIGKILL, он мог бы «защититься» от принудительного завершения, и администратор потерял бы последний способ убить зависший или вредоносный процесс.

    SIGKILL доставляется ядром напрямую и обрабатывается в контексте ядра: оно помечает процесс завершающимся, освобождает его ресурсы и удаляет из таблицы процессов. Пользовательский код (в том числе trap) в этот момент не исполняется вообще.

    Попытка trap '...' KILL в Bash молча игнорируется (или выдаёт ошибку в зависимости от версии) — обработчик просто не устанавливается.

//EXIT в Bash — это псевдосигнал (pseudo-signal), а не сигнал POSIX. Ключевые отличия:

    Его не существует в ядре. В списке сигналов (kill -l) вы не найдёте EXIT. Это внутреннее понятие Bash, привязанное к событию «оболочка завершает выполнение» — будь то нормальный выход, exit N, завершение скрипта, или завершение из-за сигнала, у которого нет своего обработчика.


2.2.8 Запустите два собственных длительно работающих процесса с разными значениями
nice. Определите их значения NI и наблюдайте за ними средствами ps или top. Объясните,
что означает увеличение nice и почему оно не гарантирует конкретного времени
выполнения.
//Процесс A: nice по умолчанию (0)
sleep 3600 &
//Процесс B: nice = 10 (ниже приоритет)
nice -n 10 sleep 3600 &

ilia@test:~$ sleep 3600 &
[1] 20319
ilia@test:~$ nice -n 10 sleep 3600 &
[2] 20327
ilia@test:~$ top -p 20319,20327

//Nice-значение — это мера «уступчивости» процесса по отношению к другим. Чем выше nice, тем ниже приоритет. nice влияет на долю CPU через веса. Каждый шаг nice примерно соответствует изменению веса на ~10%, но эффект относительный: при двух конкурирующих задачах с nice 0 и nice 1 первая получит примерно 56% CPU, вторая — 44%.

//Nice — не жёсткий контракт, а рекомендация планировщику. Причины:

    Планировщик свободен игнорировать nice. В документации GNU прямо сказано: nice — это «mere advice to the scheduler, which the scheduler is free to ignore». Ядро не обязано выделять процессу фиксированную долю CPU или гарантировать, что он получит управление к определённому моменту.

    Доля CPU зависит от конкуренции.

    Другие факторы планирования. На решение планировщика влияют не только nice: политика планирования (SCHED_OTHER, SCHED_BATCH, SCHED_IDLE), привязка к CPU (affinity), I/O-ожидания, приоритеты прерываний и т.д.

2.2.9 Измените значение nice одного из своих процессов с помощью renice в сторону
меньшего приоритета. Затем попробуйте вернуть прежнее значение без
административных полномочий. Объясните результат с учетом прав пользователя.
ilia@test:~$ renice -n 5 20327
renice: failed to set priority for 20327 (process ID): Permission denied
ilia@test:~$ sudo renice -n 5 20327
[sudo] password for ilia: 
20327 (process ID) old priority 10, new priority 5
ilia@test:~$ renice -n 10 20327
20327 (process ID) old priority 5, new priority 10

//Этот результат определяется правилами ядра Linux в отношении приоритетов процессов:

    Обычные пользователи могут только «уступать»: чтобы предотвратить получение обычными пользователями несправедливого преимущества в ресурсах ЦП, правила безопасности требуют, чтобы непривилегированные пользователи могли только увеличивать nice-значение (снижать приоритет). Такие изменения необратимы для обычных пользователей, если только они не обладают специальными возможностями.

//В современных ядрах Linux (начиная с версии 2.6.12) существует исключение: если администратор установил для пользователя соответствующий мягкий лимит RLIMIT_NICE, пользователь может в определённых пределах понижать nice-значение. Однако в конфигурации по умолчанию обычные пользователи не могут этого делать.


2.2.10 Запустите вложенную оболочку Bash и определите ее PID. С помощью встроенной
команды exec замените образ вложенной оболочки другой программой. Сравните PID до и
после замены и объясните, почему исходная оболочка перестала работать.
ilia@test:~$ echo $$
9969            // PID текущей (исходной) оболочки
ilia@test:~$ bash
ilia@test:~$ echo $$
20630           // PID новой оболочки bash (текущее окно никак не изменилось)
ilia@test:~$ ps -p 20630 -o pid,ppid,stat,cmd
    PID    PPID STAT CMD
  20630    9969 S    bash       //PPID соответствует PID исходной оболочки 
ilia@test:~$ exec sleep 400
// в новом окне
ilia@test:~$ ps -p 20630 -o pid,ppid,stat,cmd
    PID    PPID STAT CMD
  20630    9969 S+   sleep 400
// в старом окне
^C
ilia@test:~$ echo $$
9969

//Оболочка перестала работать, потому что ее больше не было, ее заменила программа sleep. Причина: exec не создаёт новый процесс, а подменяет образ существующего. PID, PPID и место в таблице процессов сохраняются; меняются только код, данные и стек, загруженные в адресное пространство процесса.


## 2.3. Файловые дескрипторы и каналы

2.3.1 Изучите каталог /proc/$$/fd текущей оболочки Bash. Определите назначения
дескрипторов 0, 1 и 2 и объекты, на которые они указывают. Сравните эти сведения с
символическими ссылками /dev/stdin, /dev/stdout и /dev/stderr.
ilia@test:~$ ls -l /proc/$$/fd
total 0
lrwx------ 1 ilia ilia 64 Dec 11 23:04 0 -> /dev/pts/0
lrwx------ 1 ilia ilia 64 Dec 11 23:04 1 -> /dev/pts/0
lrwx------ 1 ilia ilia 64 Dec 11 23:04 2 -> /dev/pts/0
lrwx------ 1 ilia ilia 64 Dec 11 23:04 255 -> /dev/pts/0
ilia@test:~$ ls -l /dev/{stdin,stdout,stderr}
lrwxrwxrwx 1 root root 15 Nov 14 00:41 /dev/stderr -> /proc/self/fd/2
lrwxrwxrwx 1 root root 15 Nov 14 00:41 /dev/stdin -> /proc/self/fd/0
lrwxrwxrwx 1 root root 15 Nov 14 00:41 /dev/stdout -> /proc/self/fd/1

Путь	        Что означает	                                        Разрешение
/proc/$$/fd/0	fd 0 конкретной оболочки с PID $$	                    /dev/pts/0
/dev/stdin	    fd 0 того процесса, который сейчас читает этот путь	    /proc/self/fd/0 → /dev/pts/0
//Когда оболочка обращается к /dev/stdin, ядро подставляет /proc/<PID_оболочки>/fd/0, что даёт тот же /dev/pts/0. Но если тот же путь откроет другой процесс с другими перенаправлениями, /dev/stdin укажет уже на его fd 0 — например, на файл или pipe.

2.3.2 Запустите команду, формирующую как обычный вывод, так и сообщение об ошибке.
Перенаправьте stdout и stderr в разные файлы и убедитесь, что информация разделена
корректно. Повторите опыт с объединением потоков в один файл.
ilia@test:~$ ls /etc/hostname /nonexistent_path > /tmp/out.txt 2> /tmp/err.txt
ilia@test:~$ cat /tmp/out.txt
/etc/hostname
ilia@test:~$ cat /tmp/err.txt 
ls: cannot access '/nonexistent_path': No such file or directory
//перенаправление в один файл
ilia@test:~$ ls /etc/hostname /nonexistent_path &> /tmp/both.txt
ilia@test:~$ cat /tmp/both.txt 
ls: cannot access '/nonexistent_path': No such file or directory
/etc/hostname


2.3.3 В текущей оболочке откройте тестовый файл на запись под дескриптором 3, а затем
отдельно на чтение под дескриптором 4. Выполните запись и чтение через
соответствующие дескрипторы. Изучите их записи в /proc/$$/fd и /proc/$$/fdinfo,
проследите за изменением позиции в файле.
ilia@test:~$ touch /tmp/test_fd.txt
ilia@test:~$ exec 3> /tmp/test_fd.txt 
ilia@test:~$ exec 4< /tmp/test_fd.txt 
ilia@test:~$ echo "Hello from fd 3" >&3
ilia@test:~$ cat /tmp/test_fd.txt 
Hello from fd 3
ilia@test:~$ read -r line <&4
ilia@test:~$ echo "$line"
Hello from fd 3
ilia@test:~$ ls -l /proc/$$/fd
...
l-wx------ 1 ilia ilia 64 Dec 12 01:39 3 -> /tmp/test_fd.txt
lr-x------ 1 ilia ilia 64 Dec 12 01:39 4 -> /tmp/test_fd.txt
ilia@test:~$ cat /proc/$$/fdinfo/3
pos:	16
flags:	0100001         //output only
mnt_id:	29
ino:	919667
[1]-  Done                    sleep 3600
ilia@test:~$ cat /proc/$$/fdinfo/4
pos:	16
flags:	0100000         //read only
mnt_id:	29
ino:	919667
[2]+  Done                    nice -n 10 sleep 3600
ilia@test:~$ echo "Another try for fd3" >&3
ilia@test:~$ cat /proc/$$/fdinfo/3
pos:	36
flags:	0100001
mnt_id:	29
ino:	919667
ilia@test:~$ cat /proc/$$/fdinfo/4
pos:	16
flags:	0100000
mnt_id:	29
ino:	919667


2.3.4 Удалите имя тестового файла из файловой системы, не закрывая открытые
дескрипторы. Попытайтесь прочитать данные по имени файла и через уже открытый
дескриптор. Объясните различия. Закройте дескрипторы и убедитесь, что они исчезли из
/proc/$$/fd.
ilia@test:~$ rm /tmp/test_fd.txt 
ilia@test:~$ cat /tmp/test_fg.txt
cat: /tmp/test_fg.txt: No such file or directory
ilia@test:~$ read -r line <&4
ilia@test:~$ echo "Line: $line"
Line: Another try for fd3

//Дескриптор ссылается на inode, а не на имя. Inode жив, пока есть открытые дескрипторы (счётчик ссылок > 0)

ilia@test:~$ exec 3>&-
ilia@test:~$ exec 4<&-
ilia@test:~$ ls -l /proc/$$/fd
total 0
lrwx------ 1 ilia ilia 64 Dec 11 23:04 0 -> /dev/pts/0
lrwx------ 1 ilia ilia 64 Dec 11 23:04 1 -> /dev/pts/0
lrwx------ 1 ilia ilia 64 Dec 11 23:04 2 -> /dev/pts/0
lrwx------ 1 ilia ilia 64 Dec 11 23:04 255 -> /dev/pts/0


2.3.5 Постройте конвейер из двух длительно работающих команд: первая читает строки из
терминала, вторая преобразует их и выводит результат. Пока конвейер работает, из
другого терминала найдите оба процесса и изучите их каталоги /proc/<PID>/fd.
Определите, какие дескрипторы соединены одним неименованным каналом.
ilia@test:~$ cat | tr 'a-z' 'A-Z'
//в другом окне
ilia@test:~$ ps -ef | grep -E 'cat|tr'
...
ilia       21657    9969  0 01:57 pts/0    00:00:00 cat
ilia       21658    9969  0 01:57 pts/0    00:00:00 tr a-z A-Z
ilia@test:~$ ls -l /proc/21657/fd
total 0
lrwx------ 1 ilia ilia 64 Dec 12 01:59 0 -> /dev/pts/0
l-wx------ 1 ilia ilia 64 Dec 12 01:59 1 -> 'pipe:[113721]'
lrwx------ 1 ilia ilia 64 Dec 12 01:59 2 -> /dev/pts/0
ilia@test:~$ ls -l /proc/21658/fd
total 0
lr-x------ 1 ilia ilia 64 Dec 12 01:59 0 -> 'pipe:[113721]'
lrwx------ 1 ilia ilia 64 Dec 12 01:59 1 -> /dev/pts/0
lrwx------ 1 ilia ilia 64 Dec 12 01:59 2 -> /dev/pts/0


2.3.6 Создайте именованный канал FIFO в собственном рабочем каталоге. Определите его
тип, владельца и права доступа. Сравните внешний вид и поведение FIFO с обычным
файлом.
ilia@test:~$ mkfifo MYfifo
ilia@test:~$ ls -l MYfifo 
prw-rw-r-- 1 ilia ilia 0 Dec 12 02:04 MYfifo
ilia@test:~$ touch NewRightFile
ilia@test:~$ ls -l MYfifo NewRigthFile 
prw-rw-r-- 1 ilia ilia 0 Dec 12 02:04 MYfifo
-rw-rw-rw- 1 ilia ilia 0 Oct 31 16:10 NewRigthFile

ilia@test:~$ echo "Hello" > NewRigthFile 
ilia@test:~$ cat NewRigthFile 
Hello
ilia@test:~$ echo "Hello again" >> NewRigthFile 
ilia@test:~$ cat NewRigthFile 
Hello
Hello again

ilia@test:~$ cat MYfifo
// ждет записывающего, не реагирует на ввод с окна.
^C
ilia@test:~$ echo "Hello..." > MYfifo 
//снова завис, ждет читающего
^C


2.3.7 Организуйте обмен несколькими строками через FIFO между процессами в двух
независимых окнах терминала. Проверьте, что происходит при открытии канала на чтение
без записывающей стороны и наоборот. Исследуйте поведение читателя после закрытия
канала записывающим процессом.
//окно 1
ilia@test:~$ cat MYfifo
// ждет записывающего
//окно 2
ilia@test:~$ echo "Hello again" > MYfifo        //нет зависания
//окно 1
Hello again

//окно 2
ilia@test:~$ echo "Hello another time" > MYfifo //окно зависло
//окно 1
ilia@test:~$ cat MYfifo 
Hello another time
//окно 2 заработало


2.3.8 Подключите к одному FIFO два читающих процесса и один записывающий.
Передайте достаточно много строк и исследуйте, получают ли оба читателя одинаковые
копии данных или читают общий поток. Не предполагайте заранее, как строки
распределятся между ними.
//окно 1
ilia@test:~$ while IFS= read -r line; do echo "READER1: $line"; done < MYfifo   //ждет
//окно 2
ilia@test:~$ while IFS= read -r line; do echo "READER_2_: $line"; done < MYfifo //тоже ждет
//окно 3
ilia@test:~$ for i in $(seq 1 20); do echo "line-$i"; done > MYfifo 
//вывод окна 1:
READER1: line-2
READER1: e
READER1: line5
READER1: lineline
READER1: line-19
//вывод окна 2
READER_2_: line-1
READER_2_: lin-3line-4
READER_2_: -line-6
READER_2_: -7
READER_2_: -8line-9
READER_2_: line-10
READER_2_: line-11
READER_2_: line-12
READER_2_: line-13
READER_2_: line-14
READER_2_: line-15
READER_2_: line-16
READER_2_: line-17
READER_2_: line-18
READER_2_: line-20
ilia@test:~$ rm MYfifo


2.3.9 Ограничьте доступ к созданному FIFO так, чтобы читать и записывать в него мог
только владелец. Убедитесь в корректности прав доступа и объясните, как права на FIFO
ограничивают возможность межпроцессного взаимодействия. Удалите FIFO после
завершения опыта.
ilia@test:~$ mkfifo myfifo
ilia@test:~$ chmod 600 myfifo
ilia@test:~$ ls -l ./myfifo
prw------- 1 ilia ilia 0 Dec 12 13:13 ./myfifo
ilia@test:~$ cat myfifo &
[1] 26031
//окно 2
ilia@test:~$ echo "Hello" > myfifo
//окно 1
ilia@test:~$ Hello

[1]+  Done                    cat myfifo

ilia@test:~$ sudo -u NewTodayUSER1 cat myfifo 
[sudo] password for ilia: 
cat: myfifo: Permission denied
ilia@test:~$ sudo -u NewTodayUSER1 sh -c 'echo "Hello from another user" > myfifo' 
sh: 1: cannot create myfifo: Permission denied


## 2.4. Программное управление процессами

2.4.1 Напишите на языке C программу pinfo, выводящую PID, PPID, реальный и
эффективный UID своего процесса. Запустите ее из разных окон терминала и сравните
результаты с ps и /proc/<PID>/status.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ gcc pinfo.c -o pinfo
//окно 1
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./pinfo
PID  = 21931
PPID = 20653
RUID = 1001
EUID = 1001
//окно 2
ilia@test:~$ /mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts/pinfo
PID  = 21961
PPID = 9969
RUID = 1001
EUID = 1001
//перекомпилируем, но теперь с вызовом sleep(300)
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./pinfo
PID  = 22022
PPID = 20653
RUID = 1001
EUID = 1001
//окно 2
ilia@test:~$ ps -o pid,ppid,uid,euid,ruid,cmd -p 22022
    PID    PPID   UID  EUID  RUID CMD
  22022   20653  1001  1001  1001 ./pinfo
ilia@test:~$ cat /proc/22022/status | grep -E '^(Pid|PPid|Uid|Gid):'
Pid:	22022
PPid:	20653
Uid:	1001	1001	1001	1001
Gid:	1001	1001	1001	1001


2.4.2 Напишите программу forkdemo, создающую один дочерний процесс с помощью
fork(). Родитель и потомок должны выводить свои PID и PPID, а затем независимо
изменять исходно одинаковое значение переменной. Сравните значения и адреса
переменной в обоих процессах; объясните результат и возможный порядок строк вывода.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ gcc forkdemo.c -o forkdemo
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./forkdemo
BEFORE fork: pid=22251, &value=0x7ffdc80bf900, value=42
PARENT: pid=22251, ppid=20653, &value=0x7ffdc80bf900, value=42
CHILD : pid=22252, ppid=22251, &value=0x7ffdc80bf900, value=42
CHILD : after change, &value=0x7ffdc80bf900, value=100
PARENT: after change, &value=0x7ffdc80bf900, value=200

//Значение переменной: Значения независимы — изменение в одном процессе не видно другому.

//Адрес переменной: &value одинаков в обоих процессах (например, 0x7ffd12345678). Но это не означает, что они делят одну ячейку памяти.

    Виртуальные адреса в обоих процессах совпадают, потому что потомок — копия, но это разные физические страницы (после первой записи COW разводит их). Поэтому &value одинаков, а значения после изменения — разные

//Порядок строк вывода:

    После fork() родитель и потомок выполняются параллельно, и планировщик решает, кто и когда получит CPU. Поэтому строки PARENT: и CHILD: могут идти в любом порядке и чередоваться.

    Гарантировано BEFORE fork: выводится до fork() (один раз). Строки после fork() — в произвольном порядке относительно друг друга.
    Гарантировано вывод PARENT: after change после вывода CHILD: after change, поскольку присутствует wait(NULL), дожидающийся завершения потомка

//Если не сделать fflush(stdout) перед fork(), буфер stdout (при выводе в терминал — line-buffered, но при перенаправлении в файл — block-buffered) скопировался бы в потомка, и строка BEFORE fork: могла бы напечататься дважды (один раз из родителя, один раз из потомка при сбросе буфера).


2.4.3 Модифицируйте программу forkdemo так, чтобы родитель создавал трех потомков и
ожидал завершения каждого посредством waitpid(). Дочерние процессы должны
завершаться с различными кодами. Выведите PID и код завершения каждого потомка.
Предусмотрите отдельный запуск, при котором один из потомков завершается по сигналу,
и отличайте этот случай от обычного завершения.
//собираем новую программу
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ gcc forkdemo_3.c -o forkdemo3

ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./forkdemo3
CHILD 1: pid=22462, ppid=22460
CHILD 1: exiting with code 11
CHILD 0: pid=22461, ppid=22460
CHILD 0: exiting with code 10
CHILD 2: pid=22463, ppid=22460
CHILD 2: exiting with code 12
PARENT: child pid=22461 exited normally, exit code=10
PARENT: child pid=22462 exited normally, exit code=11
PARENT: child pid=22463 exited normally, exit code=12

ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./forkdemo3 s
CHILD 0: pid=22465, ppid=22464
CHILD 2: pid=22467, ppid=22464
CHILD 2: raising SIGSEGV
CHILD 0: exiting with code 10
CHILD 1: pid=22466, ppid=22464
CHILD 1: exiting with code 11
PARENT: child pid=22465 exited normally, exit code=10
PARENT: child pid=22466 exited normally, exit code=11
PARENT: child pid=22467 terminated by signal 11 (Segmentation fault)


2.4.4 Создайте две программы на C: launcher и childinfo. Первая должна заменять свой
образ программой childinfo с помощью execve(), явно передавая несколько аргументов и
заранее заданные неконфиденциальные переменные окружения. Вторая должна выводить
PID, аргументы и переданные переменные. Сравните PID до и после execve() и проверьте
обработку ошибки при указании несуществующего исполняемого файла.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ gcc 2_4_4-launcher.c -o launcher
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ gcc 2_4_4-childinfo.c -o childinfo
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./launcher 
=== launcher ===
PID before execve = 22693
launcher: calling execve("./childinfo", ...)
=== childinfo ===
PID  = 22693
PPID = 20653
argc = 4
argv[0] = "childinfo"
argv[1] = "alpha"
argv[2] = "beta"
argv[3] = "gamma=42"
--- environment (все переменные) ---
  MYVAR1=hello
  MYVAR2=world
  PATH=/usr/local/bin:/usr/bin:/bin
  HOME=/tmp
--- конкретные переменные ---
  MYVAR1 = hello
  MYVAR2 = world
  PATH = /usr/local/bin:/usr/bin:/bin
  HOME = /tmp

ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./launcher /no/such/file
=== launcher ===
PID before execve = 22699
launcher: calling execve("/no/such/file", ...)
execve failed: No such file or directory (errno=2)


2.4.5 Напишите программу signalwatch, которая устанавливает обработчики SIGUSR1 и
SIGTERM с помощью sigaction(). При получении SIGUSR1 программа должна
регистрировать событие и продолжать работу, а при SIGTERM — корректно завершаться.
В обработчиках используйте только изменение флагов типа volatile sig_atomic_t; вывод
сообщений и освобождение ресурсов выполняйте вне обработчиков.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./signalwatch &
[1] 22867
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ signalwatch: pid=22867, waiting for SIGUSR1/SIGTERM
kill -USR1 22867
signalwatch: got SIGUSR1 (total=1)
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ kill -USR1 22867
signalwatch: got SIGUSR1 (total=2)
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ kill -USR1 22867
signalwatch: got SIGUSR1 (total=3)
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ kill -TERM 22867
signalwatch: got SIGTERM, cleaning up...
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ signalwatch: bye (SIGUSR1 received 3 times)

[1]+  Done                    ./signalwatch


2.4.6 Напишите программу pipe-demo, порождающую дочерний процесс и передающую
через неименованный канал pipe() последовательность строк от потомка к родителю.
Родитель должен прочитать все данные, определить момент окончания потока и
дождаться завершения потомка. Проверьте, что неиспользуемые концы канала
закрываются в обоих процессах и что программа не зависает при завершении потомка.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./pipe-demo 
parent got line 1: message #1 from child (pid=22893)
parent got line 2: message #2 from child (pid=22893)
parent got line 3: message #3 from child (pid=22893)
parent got line 4: message #4 from child (pid=22893)
parent got line 5: message #5 from child (pid=22893)
parent: child 22893 exited with code 0
parent: EOF reached, total_bytes=170, lines=5


2.4.7 Создайте две отдельные программы fifo-writer и fifo-reader, взаимодействующие
через именованный канал в рабочем каталоге. Предусмотрите проверку ошибок открытия,
чтения и записи, а также корректную обработку окончания потока. Установите права на
FIFO, ограничивающие доступ посторонних пользователей.
//см. файлы исходных кодов


2.4.8 Создайте пару программ shm-writer и shm-reader, обменивающихся строкой через
разделяемую память System V с использованием shmget(), shmat() и shmdt(). Организуйте
последовательное выполнение: первая программа создает сегмент и выводит его
идентификатор, вторая получает этот идентификатор как аргумент и читает записанную
строку. При создании сегмента установите права 0600, проверьте его наличие средствами
ipcs и предусмотрите удаление посредством shmctl() после окончания работы.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./shm-writer
22
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ipcs -m

------ Shared Memory Segments --------
key        shmid      owner      perms      bytes      nattch     status      
0x00000000 17         ilia       600        8388608    2          dest         
0x00000000 22         ilia       600        1024       0      
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./shm-reader
Usage: ./shm-reader <shmid>
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./shm-reader 22
Received: Hello from shm-writer!
Shared memory segment 22 removed.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ipcs -m

------ Shared Memory Segments --------
key        shmid      owner      perms      bytes      nattch     status      
0x00000000 17         ilia       600        8388608    2          dest 


2.4.9 Напишите программу на языке C, которая выделяет несколько мегабайт памяти,
записывает данные в выделенную область, после чего создает дочерний процесс с
помощью fork(). Определите адрес выделенной области в родительском и дочернем
процессах. Измените часть данных только в дочернем процессе и проверьте их значения у
родителя. Исследуйте изменение показателей разделяемой и частной памяти обоих
процессов через /proc/<PID>/smaps или /proc/<PID>/smaps_rollup. Объясните, каким
образом механизм copy-on-write позволяет избежать немедленного копирования всей
памяти родителя.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./COW_demo 
Parent PID: 23340
Buffer address in parent: 0x7570d35ff010
Parent buffer[0] = A

Child  PID: 23341
Buffer address in child:  0x7570d35ff010
Child modified buffer[0] to: B
Child sleeping for 10 seconds (check /proc/23341/smaps_rollup)...

Parent checking buffer[0] after child modified it: A
Parent's data is INTACT (COW worked correctly).
Parent sleeping for 10 seconds (check /proc/23340/smaps_rollup)...

//в другом окне
ilia@test:~$ cat /proc/23341/smaps_rollup
578ed2095000-7fff2964f000 ---p 00000000 00:00 0                          [rollup]
Rss:                9000 kB
Pss:                4174 kB
Pss_Dirty:          4164 kB
Pss_Anon:           4164 kB
Pss_File:             10 kB
Pss_Shmem:             0 kB
Shared_Clean:        712 kB
Shared_Dirty:       8248 kB
Private_Clean:         0 kB
Private_Dirty:        40 kB
Referenced:          776 kB
Anonymous:          8288 kB

ilia@test:~$ cat /proc/23340/smaps_rollup
578ed2095000-7fff2964f000 ---p 00000000 00:00 0                          [rollup]
Rss:                9920 kB
Pss:                4191 kB
Pss_Dirty:          4168 kB
Pss_Anon:           4168 kB
Pss_File:             23 kB
Pss_Shmem:             0 kB
Shared_Clean:       1624 kB
Shared_Dirty:       8248 kB
Private_Clean:         4 kB
Private_Dirty:        44 kB
Referenced:         9920 kB
Anonymous:          8292 kB

//Как COW избегает немедленного копирования:

При вызове fork() ядро Linux не копирует физическую память родителя. Вместо этого оно:

    Создаёт для дочернего процесса копию таблиц страниц (page tables). Это относительно небольшая структура данных.

    Помечает все страницы родителя (и, соответственно, дочернего процесса) как доступные только для чтения (read-only) и увеличивает счётчик ссылок на них.

    Оба процесса теперь имеют свои таблицы страниц, которые указывают на одни и те же физические страницы.

Копирование конкретной страницы происходит лениво — только в момент, когда один из процессов пытается в неё записать. Если процесс только читает память или вообще не обращается к ней, копирования не происходит вовсе. 


2.4.10 Напишите программу на языке C, которая создает дочерний процесс. Дочерний
процесс должен завершаться сразу после запуска, а родительский — продолжать работу в
течение 15 секунд, не вызывая wait() или waitpid(). Во втором терминале определите
состояние завершившегося потомка и его PID и PPID. Модифицируйте программу так,
чтобы родитель получал информацию о завершении потомка с помощью waitpid().
Сравните поведение двух версий программы и объясните, почему в первом случае
возникает процесс-зомби.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./zombie-demo 
Parent (PID 23375) created child with PID 23376.
Parent is sleeping 15 seconds WITHOUT calling wait()/waitpid().
Check the child's state in another terminal, e.g.:
  ps -o pid,ppid,state,cmd -p 23376
  cat /proc/23376/status | grep -E 'State|PPid'
Child (PID 23376) started and will exit immediately.

//в другом окне
ilia@test:~$ ps -o pid,ppid,stat,cmd -p 23376
    PID    PPID STAT CMD
  23376   23375 Z+   [zombie-demo] <defunct>

ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./waitpid-demo 
Parent (PID 23380) created child with PID 23381.
Child (PID 23381) started and will exit immediately.
waitpid() returned for child PID 23381
Child exited normally with code 42
Parent continues working for 15 seconds...
//в другом окне
ilia@test:~$ ps -o pid,ppid,stat,cmd -p 23381
    PID    PPID STAT CMD

//В UNIX-подобных системах завершение процесса — это двухфазный процесс:

    Процесс завершается (exit() / _exit()). Ядро освобождает почти все его ресурсы: память, файловые дескрипторы, таблицы страниц, открытые файлы. Но не удаляет запись в таблице процессов (task_struct).

    Родитель должен «пожать» (reap) завершившегося потомка, вызвав wait() / waitpid(). Только после этого ядро окончательно удаляет запись о потомке.


2.4.11 Напишите программу, которая создает дочерний процесс, после чего родительский
процесс завершается раньше своего потомка. Дочерний процесс должен определить свой
PPID до завершения родителя и повторно определить его после завершения родителя.
Организуйте синхронизацию процессов так, чтобы результаты эксперимента не зависели
от случайного порядка их выполнения. Определите, какой процесс стал новым родителем
потомка. Объясните механизм переназначения родительского процесса и отличие
осиротевшего процесса от процесса-зомби.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./orphan_child-demo
[Parent] PID = 23399, child PID = 23400
[Parent] Exiting now. Child will be orphaned.
[Child] PID = 23400, PPID before parent exit = 23399
[Child] PPID after parent exit = 1668
[Child] Parent was reparented (orphaned).

ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ps -o pid,ppid,stat,cmd -p 1668
    PID    PPID STAT CMD
   1668       1 Ss   /usr/lib/systemd/systemd --user

//В Unix-подобных системах каждый процесс (кроме самого первого) имеет родителя. Когда родитель завершается, его дочерние процессы не могут остаться с «мёртвым» родителем — это нарушило бы древовидную структуру процессов. Ядро автоматически выполняет переназначение родителя (reparenting): оно устанавливает в качестве нового родителя осиротевшего процесса заранее определённый системный процесс.

    Традиционно: это процесс init с PID 1, который создаётся ядром при загрузке и никогда не завершается. Он автоматически «усыновляет» всех сирот и в конечном итоге вызывает для них wait(), когда они завершаются.

    Современный Linux: может использоваться «subreaper» (процесс, явно назначенный через prctl(PR_SET_CHILD_SUBREAPER)), но в большинстве дистрибутивов по умолчанию эту роль по-прежнему выполняет PID 1 (обычно systemd или аналог).

//осиротевший процесс — это «живой, но без родителя», зомби-процесс — это «мёртвый, но не похороненный».


2.4.12 Напишите программу на языке C, создающую три дополнительных потока с помощью pthread_create(). Каждый поток должен выводить PID процесса, собственный TID и значение общей переменной. Организуйте изменение общей переменной несколькими потоками с использованием мьютекса и корректное ожидание их завершения. Во время работы программы исследуйте содержимое каталога /proc/<PID>/task. Сравните полученные результаты с программой, создающей несколько процессов при помощи fork(). Объясните различия в идентификаторах и организации адресного пространства процессов и потоков.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ gcc -pthread threads-demo.c -o threads-demo
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./threads-demo
[Main] PID = 23638, main TID = 23638
[Main] Creating 3 threads...
[Thread 1] PID = 23638, TID = 23639, shared_counter: 0 -> 1
[Thread 2] PID = 23638, TID = 23640, shared_counter: 1 -> 2
[Main] Sleeping 20 seconds. Check /proc/23638/task now.
[Thread 3] PID = 23638, TID = 23641, shared_counter: 2 -> 3
[Main] All threads joined. Final shared_counter = 3
// параллельно в другом окне:
ilia@test:~$ ls -l /proc/23638/task
total 0
dr-xr-xr-x 7 ilia ilia 0 Dec 12 06:00 23638
dr-xr-xr-x 7 ilia ilia 0 Dec 12 06:00 23639
dr-xr-xr-x 7 ilia ilia 0 Dec 12 06:00 23640
dr-xr-xr-x 7 ilia ilia 0 Dec 12 06:00 23641

//Идентификаторы. В Linux ядро не делает принципиального различия между процессами и потоками на уровне планировщика — и те, и другие представлены структурой task_struct и называются «задачами» (tasks). Разница в том, что потоки одного процесса разделяют часть ресурсов (адресное пространство, файловые дескрипторы, обработчики сигналов и т.д.), а процессы — нет. Для группировки таких задач вводится понятие thread group:

    TGID (Thread Group ID) — идентификатор группы потоков; то, что пользователь называет «PID процесса». Он равен TID главного потока.

    PID (в контексте ядра, поле Pid в /proc/.../status) — это фактически TID конкретной задачи.

    TID — уникальный идентификатор каждой задачи (потока) в системе.

Именно поэтому getpid() возвращает одинаковое значение во всех потоках (это TGID), а syscall(SYS_gettid) — разное (это TID).

//Адресное пространство. При pthread_create() новая задача получает указатель на ту же самую mm_struct, что и создатель. Поэтому все потоки видят одну и ту же память: одни и те же глобальные переменные, одну и ту же кучу, одни и те же отображённые файлы. Стеки при этом разные — pthread_create() заранее резервирует под каждый поток отдельный регион в общем адресном пространстве (обычно 8 МБ по умолчанию, настраивается через pthread_attr_setstacksize).


2.4.13 Используя утилиту strace, исследуйте выполнение написанных ранее программ
forkdemo, launcher и myrun. Определите фактически выполняемые системные вызовы,
связанные с созданием процессов, заменой исполняемой программы, ожиданием потомков
и завершением процессов. Повторите исследование с отслеживанием дочерних процессов.
Сравните последовательности системных вызовов в программах, использующих fork() и
execve(). Объясните различие между библиотечным интерфейсом и обращением к ядру
Linux.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ strace -e trace=process -o /tmp/forkdemo_nochildtrace.trace ./forkdemo
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ strace -f -e trace=process -o /tmp/forkdemo_all.trace ./forkdemo
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ strace -e trace=process -o /tmp/launcher_nochildtrace.trace ./launcher 
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ strace -f -e trace=process -o /tmp/launcher_all.trace ./launcher 

ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ cat /tmp/forkdemo_nochildtrace.trace 
execve("./forkdemo", ["./forkdemo"], 0x7ffc2db97030 /* 49 vars */) = 0
clone(child_stack=NULL, flags=CLONE_CHILD_CLEARTID|CLONE_CHILD_SETTID|SIGCHLD, child_tidptr=0x70db99354a10) = 23853
--- SIGCHLD {si_signo=SIGCHLD, si_code=CLD_EXITED, si_pid=23853, si_uid=1001, si_status=0, si_utime=0, si_stime=0} ---
wait4(-1, NULL, 0, NULL)                = 23853
exit_group(0)                           = ?
+++ exited with 0 +++

ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ cat /tmp/forkdemo_all.trace 
23857 execve("./forkdemo", ["./forkdemo"], 0x7ffc0e8b9918 /* 49 vars */) = 0
23857 clone(child_stack=NULL, flags=CLONE_CHILD_CLEARTID|CLONE_CHILD_SETTID|SIGCHLD, child_tidptr=0x7f997cdd9a10) = 23858
23857 wait4(-1,  <unfinished ...>
23858 exit_group(0)                     = ?
23858 +++ exited with 0 +++
23857 <... wait4 resumed>NULL, 0, NULL) = 23858
23857 --- SIGCHLD {si_signo=SIGCHLD, si_code=CLD_EXITED, si_pid=23858, si_uid=1001, si_status=0, si_utime=0, si_stime=0} ---
23857 exit_group(0)                     = ?
23857 +++ exited with 0 +++

ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ cat /tmp/launcher_nochildtrace.trace 
execve("./launcher", ["./launcher"], 0x7ffc42c11440 /* 49 vars */) = 0
execve("./childinfo", ["childinfo", "alpha", "beta", "gamma=42"], 0x7ffde5f18980 /* 4 vars */) = 0
exit_group(0)                           = ?
+++ exited with 0 +++

ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ cat /tmp/launcher_all.trace 
23870 execve("./launcher", ["./launcher"], 0x7ffda6ecd568 /* 49 vars */) = 0
23870 execve("./childinfo", ["childinfo", "alpha", "beta", "gamma=42"], 0x7ffc0f5ff6a0 /* 4 vars */) = 0
23870 exit_group(0)                     = ?
23870 +++ exited with 0 +++

//Результаты strace наглядно демонстрируют разницу между тем, что вызывает программист, и тем, что на самом деле выполняет ядро.

    Библиотечный интерфейс (glibc): Когда вы пишете в коде fork(), wait() или exit(), вы вызываете функции из стандартной библиотеки C. Эти функции предоставляют удобный, переносимый интерфейс (POSIX) и скрывают детали реализации ядра.

    Системные вызовы (ядро Linux): strace показывает реальные запросы к ядру. glibc «переводит» ваши вызовы в соответствующие системные вызовы:

        fork() → clone() (с флагами, имитирующими поведение fork)

        wait()/waitpid() → wait4()

        exit() → exit_group()


## 2.5. Реализация системных утилит

2.5.1 Напишите программу myps — упрощенный аналог утилиты ps. Программа должна
просматривать числовые каталоги /proc и выводить для процессов текущего пользователя
PID, PPID, состояние и имя. Сравните результат с ps. Предусмотрите, что процесс может
завершиться между обнаружением его каталога и чтением данных, и корректно
обрабатывайте отсутствие доступа к отдельным записям.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ gcc myps_source.c -o myps
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./myps
    PID    PPID  STAT CMD
   1668       1     S systemd
   1669    1668     S (sd-pam)
   1678    1668     S pipewire
   1680    1668     S pipewire
....
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ps -u "$USER" -o pid,ppid,state,comm --no-headers
   1668       1 S systemd
   1669    1668 S (sd-pam)
   1678    1668 S pipewire
   1680    1668 S pipewire
   1686    1668 S wireplumber
....

2.5.2 Напишите программу myrun, запускающую программу, имя которой и аргументы
передаются через командную строку. Реализуйте запуск посредством fork() и execvp() и
ожидание посредством waitpid() без использования system() и вызова командной
оболочки. Выведите PID потомка и причину его завершения. Проверьте корректную
обработку успешного запуска, отсутствующей программы и ненулевого кода возврата.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ gcc myrun_source.c -o myrun
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./myrun /bin/echo "Hello from myrun"
myrun: started child with PID 24795
Hello from myrun
myrun: child 24795 finished: exited normally with code 0
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./myrun echo "Hello from myrun"
myrun: started child with PID 24798
Hello from myrun
myrun: child 24798 finished: exited normally with code 0
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./myrun something "Hello from myrun"
myrun: started child with PID 24800
myrun: cannot execute 'something': No such file or directory
myrun: child 24800 finished: exited normally with code 127


2.5.3 На основе myrun разработайте программу mytimeout — упрощенный аналог утилиты
timeout. Программа принимает предельное время выполнения в секундах и запускаемую
команду с аргументами. Измеряйте время по монотонным часам. По истечении заданного
времени она должна передать дочернему процессу SIGTERM, а если он не завершился за
дополнительную короткую паузу — SIGKILL. Реализуйте ожидание завершения через
waitpid(), освобождение ресурсов и различимое сообщение о штатном завершении и
превышении времени. Ограничьте область действия непосредственным дочерним
процессом.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ gcc mytimeout_source.c -o mytimeout
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./mytimeout 2 /bin/sleep 30
mytimeout: started child with PID 24889 (timeout 2.000 s)
mytimeout: timeout reached (2.002 s), sending SIGTERM to 24889
mytimeout: TIMEOUT — child 24889 terminated by signal 15 (Terminated) [SIGTERM] after 2.054 s
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./mytimeout 5 /bin/echo "Hello"
mytimeout: started child with PID 24899 (timeout 5.000 s)
Hello
mytimeout: child 24899 finished normally with code 0 in 0.104 s



2.5.4 Разработайте программу safe-launch для безопасного запуска разрешенных команд.
Реализуйте явный список разрешенных исполняемых файлов (например, из созданных в
работе вспомогательных программ), проверку аргументов, запуск посредством execve() с
минимальным заранее сформированным окружением и закрытие ненужных файловых
дескрипторов перед запуском. Не используйте system() или shell -c. Проверьте, что
символы оболочки в пользовательском аргументе не интерпретируются как команды,
фиктивная тестовая переменная окружения вызывающего процесса не передается потомку
и запуск неразрешенной программы отклоняется. Объясните, какие угрозы ограничивает
реализованный подход.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ gcc safe_launch-source.c -o safe_launch
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./safe_launch /usr/bin/echo '; rm -r /'
; rm -r /   //игнорирется

ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ EVIL_VAR=secret ./safe_launch /usr/bin/printenv
PATH=/usr/bin:/bin
LANG=C.UTF-8
LC_ALL=C.UTF-8
HOME=/nonexistent
USER=safe-launch
LOGNAME=safe-launch
SHELL=/bin/false

//Какие угрозы ограничивает подход
    
    Запуск произвольных программ. Явный allowlist с канонизацией путей через realpath() не даёт запустить ничего, кроме перечисленных ELF-бинарников.

    Инъекция через оболочку. execve() вызывается напрямую, без system() и без sh -c. Аргументы передаются как отдельные элементы argv[]; ;, |, $(), обратные кавычки, >, <, && не интерпретируются.

    Атаки через окружение. Дочерний процесс получает фиксированный минимальный envp. Не наследуются LD_PRELOAD, LD_LIBRARY_PATH, IFS, PATH вызывающего, BASH_ENV, ENV и произвольные переменные.

    Утечка/наследование файловых дескрипторов. Все fd ≥ 3 закрываются перед execve(). Дочерний процесс не получает открытые сокеты, файлы, каналы, терминалы и т.п., которые были у safe-launch. Это снижает риск случайного или злонамеренного использования унаследованных ресурсов.

    Трюки с сигналами. Сбрасываются обработчики всех сигналов в SIG_DFL и разблокируется маска сигналов. Вызывающий процесс не может «навязать» дочернему игнорирование сигналов или их блокировку.


2.5.5 Напишите на языке C программу mypmap, которая принимает PID процесса в
качестве аргумента и выводит информацию о его виртуальном адресном пространстве.
Для каждой области программа должна отображать начальный и конечный адреса, размер,
права доступа и связанный файл, если он указан. Реализуйте подсчет суммарного размера
обнаруженных областей и возможность фильтрации по правам доступа. Сравните
результаты с системной утилитой pmap. Предусмотрите обработку ошибок при указании
несуществующего PID, отсутствии необходимых прав доступа и завершении процесса во
время чтения информации.
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ gcc mypmap_source.c -o mypmap
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./mypmap $$
PID 20653
Start             End                     Size Perms  Mapping
5f90f8422000-5f90f8452000     192.0K r--p   /usr/bin/bash
5f90f8452000-5f90f8541000     956.0K r-xp   /usr/bin/bash
5f90f8541000-5f90f8576000     212.0K r--p   /usr/bin/bash
5f90f8576000-5f90f857a000      16.0K r--p   /usr/bin/bash
5f90f857a000-5f90f8583000      36.0K rw-p   /usr/bin/bash
5f90f8583000-5f90f858e000      44.0K rw-p   [anonymous]
5f912deef000-5f912e09a000       1.7M rw-p   [heap]
75c6e5000000-75c6e5575000       5.5M r--p   /usr/lib/locale/locale-archive
75c6e557f000-75c6e5600000     516.0K rw-p   [anonymous]
75c6e5600000-75c6e5628000     160.0K r--p   /usr/lib/x86_64-linux-gnu/libc.so.6
75c6e5628000-75c6e57b1000       1.5M r-xp   /usr/lib/x86_64-linux-gnu/libc.so.6
75c6e57b1000-75c6e5800000     316.0K r--p   /usr/lib/x86_64-linux-gnu/libc.so.6
75c6e5800000-75c6e5804000      16.0K r--p   /usr/lib/x86_64-linux-gnu/libc.so.6
75c6e5804000-75c6e5806000       8.0K rw-p   /usr/lib/x86_64-linux-gnu/libc.so.6
75c6e5806000-75c6e5813000      52.0K rw-p   [anonymous]
75c6e5863000-75c6e5866000      12.0K rw-p   [anonymous]
75c6e5866000-75c6e5874000      56.0K r--p   /usr/lib/x86_64-linux-gnu/libtinfo.so.6.4
75c6e5874000-75c6e5887000      76.0K r-xp   /usr/lib/x86_64-linux-gnu/libtinfo.so.6.4
75c6e5887000-75c6e5895000      56.0K r--p   /usr/lib/x86_64-linux-gnu/libtinfo.so.6.4
75c6e5895000-75c6e5899000      16.0K r--p   /usr/lib/x86_64-linux-gnu/libtinfo.so.6.4
75c6e5899000-75c6e589a000       4.0K rw-p   /usr/lib/x86_64-linux-gnu/libtinfo.so.6.4
75c6e58a4000-75c6e58ab000      28.0K r--s   /usr/lib/x86_64-linux-gnu/gconv/gconv-modules.cache
75c6e58ab000-75c6e58ad000       8.0K rw-p   [anonymous]
75c6e58ad000-75c6e58ae000       4.0K r--p   /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
75c6e58ae000-75c6e58d9000     172.0K r-xp   /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
75c6e58d9000-75c6e58e3000      40.0K r--p   /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
75c6e58e3000-75c6e58e5000       8.0K r--p   /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
75c6e58e5000-75c6e58e7000       8.0K rw-p   /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
7ffdde6a1000-7ffdde6c2000     132.0K rw-p   [stack]
7ffdde6c9000-7ffdde6cd000      16.0K r--p   [vvar]
7ffdde6cd000-7ffdde6cf000       8.0K r-xp   [vdso]
ffffffffff600000-ffffffffff601000       4.0K --xp   [vsyscall]

Total: 32 areas, 12328960 bytes (11.8M)
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./mypmap $$ -p x
PID 20653
Filter: perms -p 0x4 (exact=0)
Start             End                     Size Perms  Mapping
5f90f8452000-5f90f8541000     956.0K r-xp   /usr/bin/bash
75c6e5628000-75c6e57b1000       1.5M r-xp   /usr/lib/x86_64-linux-gnu/libc.so.6
75c6e5874000-75c6e5887000      76.0K r-xp   /usr/lib/x86_64-linux-gnu/libtinfo.so.6.4
75c6e58ae000-75c6e58d9000     172.0K r-xp   /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
7ffdde6cd000-7ffdde6cf000       8.0K r-xp   [vdso]
ffffffffff600000-ffffffffff601000       4.0K --xp   [vsyscall]

Total: 32 areas, 12328960 bytes (11.8M)
Matched: 6 areas, 2854912 bytes (2.7M)
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./mypmap 1488
mypmap: process 1488 does not exist
ilia@test:/mnt/hgfs/Shared/OS_Safety/git_repos/Labwork4_all_scripts$ ./mypmap 1
mypmap: permission denied reading /proc/1/maps (try as owner/root; /proc may be mounted with hidepid)


2.5.6 Разработайте программу proc-audit, предназначенную для проверки соответствия
имени работающего процесса его фактическому исполняемому файлу. Программа должна
принимать PID и сопоставлять информацию из /proc/<PID>/cmdline, /proc/<PID>/comm и
символической ссылки /proc/<PID>/exe. Создайте отдельную тестовую программу и
запустите ее через execve(), передав в argv[0] имя, отличающееся от имени исполняемого
файла. Проверьте, какие средства мониторинга отображают переданное имя, а какие
позволяют определить фактический исполняемый файл. Объясните, как подобное
поведение может использоваться для маскировки процессов.

