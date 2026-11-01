Лабораторная работа №3

# Шаблон:
# номер задания
# текста задания
# строки команд... //комментарии

# 2.1
2.1.1. 
От имени обычного пользователя (не root) в домашнем каталоге создайте
каталог test и перейдите в него. Создайте файл file и определите его права
доступа.
ilia@test:~$ mkdir ~/test
ilia@test:~$ touch ~/test/file
ilia@test:~$ ls -l ~/test

2.1.2
Запретите любые действия с файлом file. Попробуйте записать любую
строку в этот файл. Попробуйте прочитать содержимое этого файла.
ilia@test:~/test$ chmod 000 file 
ilia@test:~/test$ ls -l file  // проверяем права: везде прочерки, т.е. доступ всем запрещен
ilia@test:~/test$ cat file  //Permission denied

2.1.3
Измените права доступа для file так, чтобы только текущий пользователь
мог осуществлять в него запись. Запишите любую строку в файл, а затем
попытайтесь прочитать ее
// Под текущим пользователем считаем владельца файла, выдадим ему права только на чтение
ilia@test:~/test$ chmod 200 file
ilia@test:~/test$ ls -l file  // проверяем права: --w-------
ilia@test:~/test$ cat > file <<EOF
> some sort of a string                 // записываем так, т.к. текстовые рекдакторы не работают
> EOF                                   // по причине невозможности прочитать файл
ilia@test:~/test$ cat file  //Permission denied


2.1.4
Разрешите группе текущего пользователя читать содержимое файла.
Попытайтесь прочитать содержимое файла.
ilia@test:~/test$ chmod +040 file
ilia@test:~/test$ ls -l     //новые права: --w-r-----
ilia@test:~/test$ cat file  //Permission denied: я являюсь владельцем файла, поэтому для меня 
                            //применяются ТОЛЬКО ПРАВА ВЛАДЕЛЬЦА

2.1.5
Разрешите текущему пользователю читать содержимое файла file.
Попробуйте прочитать его.
ilia@test:~/test$ chmod +400 file
ilia@test:~/test$ cat file  // УСПЕХ

2.1.6
Создайте каталог dir. Создайте в этом каталоге файл new_file, запишите в
него любую строку. Просмотрите содержимое каталога dir.
ilia@test:~$ mkdir dir
ilia@test:~$ touch ./dir/new_file
ilia@test:~$ cat > dir/new_file <<EOF
this is a string 
another string
WOW 1 more str
EOF
ilia@test:~$ ls -l ./dir/  //отображает наличие в ~/dir файла new_file, не пустого


2.1.7
Измените права доступа на каталог dir так, чтобы пользователи не имели
права на исполнение. Попытайтесь просмотреть содержимое файла new_file.
Попробуйте удалить этот файл.
ilia@test:~$ chmod -111 ./dir
ilia@test:~$ ls -l      //Проверяем и видим, что у всех пользователей права rw- на dir
ilia@test:~$ ls -l ./dir         //Permission denied + отображение списка файлов, но вместо данных о правах, числе жестких ссылок и т.д. пишет '?', видно только имя 
ilia@test:~$ rm ./dir/new_file      //rm: cannot remove './dir/new_file': Permission denied

2.1.8
Попробуйте изменить владельца файла (от имени обычного
пользователя) на root.
ilia@test:~$ chown root ./dir    // Operation not permitted
ilia@test:~$ sudo chown root ./dir   //выполняется корректно

2.1.9
Задайте права по умолчанию так, чтобы при создании файла никто не
имел к нему никакого доступа, кроме владельца. Создайте новый файл.
Убедитесь, что права выданы корректно.
//итоговые права = 666 - umask для файлов и 777 - umask для каталогов
ilia@test:~$ umask 077
ilia@test:~$ touch NewRightsFile
ilia@test:~$ ls -l NewRightsFile        //-rw------- 1 ilia ilia 0 Oct 31 16:05 NewRightsFile


2.1.10
Задайте права по умолчанию так, чтобы при создании файла все имели к
данному файлу полный доступ. Проверьте корректность выданных прав.
ilia@test:~$ umask 000
ilia@test:~$ rm NewRightsFile
ilia@test:~$ touch NewRightsFile
ilia@test:~$ ls -l NewRightsFile        //-rw-rw-rw- 1 ilia ilia 0 Oct 31 16:10 NewRigthFile

2.1.11
Откройте второе окно с терминалом и запустите оболочку с правами root
(su). От имени системного администратора измените владельца файла file на
root. Измените права доступа так, чтобы только владелец мог прочитать файл.
Завершите процесс оболочки root.
ilia@test:~$ su -        //Пароль не задан (наверное), нет возможности угадать пароль
ilia@test:~$ sudo -i     // Работает штатно
root@test:~# chown root /home/ilia/test/file
root@test:~# chmod 400 /home/ilia/test/file 
root@test:~# ls -l /home/ilia/test/file     //-r-------- 1 root ilia 23 Oct 31 11:03 /home/ilia/test/file
root@test:~# exit

2.1.12
Попытайтесь прочитать файл file от имени обычного пользователя. От
имени системного администратора измените права доступа так, чтобы группа
могла прочитать данный файл. Повторите попытку чтения от имени обычного
пользователя.
ilia@test:~$ cat ./test/file    //cat: ./test/file: Permission denied
ilia@test:~$ sudo chmod +040 ./test/file
ilia@test:~$ cat ./test/file    //корректный вывод 

 
# 2.2
2.2.1
Определите имя текущего пользователя, его UID, основной GID и список
групп, членом которых он является.
ilia@test:~$ id         //uid=1001(ilia) gid=1001(ilia) groups=1001(ilia),27(sudo),100(users)

2.2.2
Найдите запись текущего пользователя в системной базе учетных
записей. Определите имя пользователя, UID, GID, домашний каталог и
используемую командную оболочку. Найдите соответствующую запись
основной группы пользователя.
ilia@test:~$ getent passwd "$USER"      //ilia:x:1001:1001:Ilia,,,:/home/ilia:/bin/bash
ilia@test:~$ getent group "$USER"       //ilia:x:1001:

2.2.3
От имени системного администратора создайте группу labgroup.
Убедитесь, что группа создана, и определите присвоенный ей GID.
ilia@test:~$ sudo groupadd labgroup
ilia@test:~$ getent group labgroup      //labgroup:x:1002:

2.2.4
Создайте пользователя labuser с домашним каталогом и командной
оболочкой. Убедитесь, что пользователь появился в системе. Определите его
UID, основной GID, домашний каталог и оболочку.
ilia@test:~$ sudo useradd -m -s /bin/bash labuser
ilia@test:~$ getent passwd labuser      //labuser:x:1002:1003::/home/labuser:/bin/bash

2.2.5
Установите пароль для пользователя labuser. Переключитесь на учетную
запись этого пользователя. Определите текущего пользователя, его
идентификаторы и текущий рабочий каталог. После проверки вернитесь к
исходному пользователю.
ilia@test:~$ sudo passwd labuser
ilia@test:~$ su labuser
labuser@test:/home/ilia$ getent passwd $USER     //labuser:x:1002:1003::/home/labuser:/bin/bash
labuser@test:/home/ilia$ exit

2.2.6 
От имени пользователя labuser создайте файл в его домашнем каталоге.
Определите владельца и группу-владельца созданного файла. Объясните,
каким образом была выбрана группа-владелец.
ilia@test:~$ sudo -u labuser touch /home/labuser/testfile   //доступа к файлу от имени ilia нет из-за прав каталога labuser, поэтому переключимся на оболочку от имени labuser
ilia@test:~$ su labuser
labuser@test:/home/ilia$ ls -l ~/testfile   //-rw-rw-r-- 1 labuser labuser 0 Nov  1 13:39 /home/labuser/testfile
labuser@test:/home/ilia$ exit
//Если у каталога, в котором создаётся файл, установлен бит SGID, то файл наследует группу-владельца этого каталога. Иначе группа-владелец файла берётся из основной группы пользователя, создавшего файл

2.2.7
Добавьте пользователя labuser в дополнительную группу labgroup.
Проверьте список его групп. Откройте новый сеанс от имени labuser и еще раз
проверьте членство в группах. Объясните, почему изменение состава групп
может не отображаться в уже запущенном сеансе пользователя.
ilia@test:~$ sudo usermod -aG labgroup labuser
ilia@test:~$ groups labuser     //labuser : labuser labgroup
ilia@test:~$ su - labuser 
labuser@test:~$ groups labuser      //labuser : labuser labgroup
  Список групп, к которым принадлежит процесс (и сеанс оболочки), фиксируется в момент входа в систему.Ядро и оболочка не перечитывают файлы /etc/group или /etc/passwd на лету для уже запущенных процессов .
labuser@test:~$ exit

2.2.8
Создайте второго пользователя labuser2 и добавьте его в группу labgroup.
Проверьте членство обоих пользователей в этой группе.
ilia@test:~$ sudo useradd -G labgroup -s /bin/bash labuser2
ilia@test:~$ getent group labgroup      //labgroup:x:1002:labuser,labuser2

2.2.9
Создайте каталог /tmp/lab_shared. Назначьте группе labgroup
возможность чтения, записи и перехода в этот каталог, запретив доступ
остальным пользователям. Проверьте, могут ли labuser и labuser2 создавать в
нем файлы.
ilia@test:~$ mkdir /tmp/lab_shared
ilia@test:~$ sudo chgrp labgroup /tmp/lab_shared
ilia@test:~$ sudo chmod 0070 /tmp/lab_shared
ilia@test:~$ ls -l /tmp/    //d---rwx--- 2 ilia labgroup 4096 Nov  1 13:58 lab_shared
ilia@test:~$ sudo -u labuser touch /tmp/lab_shared/labu1_file   //ok
ilia@test:~$ sudo -u labuser2 touch /tmp/lab_shared/labu2_file  //ok


2.2.10
От имени labuser создайте файл в каталоге /tmp/lab_shared. Затем от
имени labuser2 попробуйте прочитать, изменить и удалить этот файл.
Определите, от каких прав зависят результаты каждой из этих операций.
ilia@test:~$ sudo -u labuser touch /tmp/lab_shared/labu1_file
ilia@test:~$ su - labuser2      //для удобства
labuser2@test:/home/ilia$ cat /tmp/lab_shared/labu1_file    //ok
labuser2@test:/home/ilia$ su - labuser  //для удобства
labuser@test:~$ cat /tmp/lab_shared/labu1_file      //ok
labuser@test:~$ touch /tmp/lab_shared/labu2_file    // Permission denied
lia@test:~$ sudo -iu labuser rm /tmp/lab_shared/labu2_file
    rm: remove write-protected regular empty file '/tmp/lab_shared/labu2_file'? y   //ok after agreement
labuser@test:~$ su - labuser2      //для удобства
labuser2@test:/home/labuser$ touch /tmp/lab_shared/labu1_file // Permission denied
labuser2@test:/home/labuser$ rm /tmp/lab_shared/labu1_file 
    rm: remove write-protected regular empty file '/tmp/lab_shared/labu1_file'? y   //ok after agreement


2.2.11
Установите для каталога /tmp/lab_shared бит SGID. Поочередно создайте
в нем новые файлы от имени labuser и labuser2. Определите группы-владельцы
созданных файлов и сравните результат с поведением каталога до установки
SGID.
ilia@test:~$ sudo chmod 2470 /tmp/lab_shared/
ilia@test:~$ ls -ld /tmp/lab_shared     //dr--rws--- 2 ilia labgroup 4096 Nov  1 14:35 /tmp/lab_shared
ilia@test:~$ sudo -u labuser touch /tmp/lab_shared/labu1file
ilia@test:~$ sudo -u labuser2 touch /tmp/lab_shared/labu2file
ilia@test:~$ sudo ls -l /tmp/lab_shared/
    //-rw-rw-r-- 1 labuser  labgroup 0 Nov  1 14:39 labu1file
    //-rw-rw-r-- 1 labuser2 labgroup 0 Nov  1 14:40 labu2file
    //группа-владелец теперь совпадает с группой-владельцем каталога


2.2.12
Создайте отдельный общий каталог, в котором все пользователи могут
создавать файлы. Установите для этого каталога sticky bit. Создайте файлы от
имени labuser и labuser2, после чего попробуйте от имени одного пользователя
удалить файл другого пользователя. Объясните полученный результат.
ilia@test:~$ mkdir /tmp/all_access
ilia@test:~$ sudo chmod 1777 /tmp/all_access
ilia@test:~$ sudo -u labuser touch /tmp/all_access/afile
ilia@test:~$ sudo -u labuser2 touch /tmp/all_access/bfile
ilia@test:~$ sudo -u labuser rm /tmp/all_access/bfile   //Operation not permitted
//Причина в работе sticky bit в правах каталога (удаление - это операция над каталогом)


2.2.13
Заблокируйте учетную запись labuser. Попробуйте выполнить вход в
систему от имени этого пользователя. Затем разблокируйте учетную запись и
повторите проверку.
ilia@test:~$ sudo usermod -L labuser
ilia@test:~$ su - labuser       //su: Authentication failure
ilia@test:~$ sudo usermod -U labuser
ilia@test:~$ su - labuser       //ok

2.2.14
Получите информацию о сроке действия пароля пользователя labuser.
Измените параметры так, чтобы пароль пользователя требовалось сменить при
следующем входе в систему. Проверьте результат.
ilia@test:~$ sudo chage -l labuser  //password expires    never
ilia@test:~$ sudo chage -d 0 labuser
ilia@test:~$ sudo chage -l labuser
    //Last password change					: password must be changed
ilia@test:~$ su - labuser           //su: Authentication token manipulation error


2.2.15
Измените командную оболочку пользователя labuser. Проверьте
изменение в системной базе учетных записей. После выполнения задания
верните исходную оболочку.
ilia@test:~$ sudo usermod -s /bin/sh labuser
ilia@test:~$ getent passwd labuser
    //labuser:x:1002:1003::/home/labuser:/bin/sh
ilia@test:~$ sudo usermod -s /bin/bash labuser
ilia@test:~$ getent passwd labuser
    //labuser:x:1002:1003::/home/labuser:/bin/bash

2.2.16
Удалите пользователя labuser2, сохранив его домашний каталог.
Проверьте наличие домашнего каталога и файлов пользователя после удаления
учетной записи. Определите, каким образом теперь отображается владелец
оставшихся файлов.
ilia@test:~$ sudo userdel labuser2
ilia@test:~$ getent passwd labuser2 //ничего
ilia@test:~$ ls -la /home   //каталог в наличии
ilia@test:~$ sudo ls -la /tmp/lab_shared
    //-rw-rw-r--  1    1003 labgroup    0 Nov  1 14:40 labu2file

2.2.17
Просмотрите содержимое файла /etc/passwd. Найдите несколько
учетных записей, предназначенных для запуска системных служб. Для каждой
выбранной учетной записи определите UID и GID, домашний каталог,
командную оболочку. Сравните полученные параметры с параметрами
обычного пользователя.
ilia@test:~$ cat /etc/passwd
Примеры:    sys: UDI=3, GID=3, homedir=/dev, shell=/usr/sbin/nologin
            sync: UID=4, GID=65534, homedir=/bin, shell=/bin/sync
//Особенность shell - nologin просто выводит сообщение и завершает сеанс, что является мерой безопасности


2.2.18
Изучите параметры UID_MIN, UID_MAX, SYS_UID_MIN и
SYS_UID_MAX в файле /etc/login.defs. Определите диапазоны
идентификаторов, предназначенные в данной системе для обычных и
системных учетных записей. Проверьте, соответствуют ли этим диапазонам
учетные записи из /etc/passwd.
grep -E '(UID_MIN|UID_MAX|SYS_UID_MIN|SYS_UID_MAX)' /etc/login.defs
    //UID_MIN			 1000
    //UID_MAX			60000
    //#SYS_UID_MIN		  100
    //#SYS_UID_MAX		  999
//Есть очевидно системные UID, не принадлежащие диапазону [100; 999]
// В файле для этих полей есть описание:
//  # Min/max values for automatic uid selection in useradd

2.2.19
Создайте обычного пользователя testuser и системного пользователя
testsystem. Сравните параметры этих учетных записей.
ilia@test:~$ sudo useradd -m -s /bin/bash testuser
ilia@test:~$ sudo useradd -r testsystem
    //testuser:x:1003:1004::/home/testuser:/bin/bash
    //testsystem:x:999:990::/home/testsystem:/bin/sh
ilia@test:~$ ls -la /home
    //total 20
    //drwxr-xr-x  5 root     root     4096 Nov  1 19:28 .
    //drwxr-xr-x 23 root     root     4096 Sep 18 23:02 ..
    //drwxr-x--- 18 ilia     ilia     4096 Nov  1 19:19 ilia
    //drwxr-x---  2 labuser  labuser  4096 Nov  1 16:54 labuser
    //drwxr-x---  2 testuser testuser 4096 Nov  1 19:17 testuser
    // т.е. домашнего каталога для  testsystem на самом деле нет

2.2.20
Удалите учетную запись testsystem. Повторно создайте ее с явным
требованием создать домашний каталог. Проверьте результат и объясните
отличие от поведения команды создания системного пользователя без
дополнительных параметров.
ilia@test:~$ sudo userdel -r testsystem
ilia@test:~$ sudo useradd -m -r testsystem
ilia@test:~$ getent passwd testsystem 
    //testsystem:x:999:990::/home/testsystem:/bin/sh - НОЛЬ ОТЛИЧИЙ
ilia@test:~$ ls -la /home
    //total 24
    //drwxr-xr-x  6 root       root       4096 Nov  1 19:33 .
    //drwxr-xr-x 23 root       root       4096 Sep 18 23:02 ..
    //drwxr-x--- 18 ilia       ilia       4096 Nov  1 19:19 ilia
    //drwxr-x---  2 labuser    labuser    4096 Nov  1 16:54 labuser
    //drwxr-x---  2 testsystem testsystem 4096 Nov  1 19:33 testsystem
    //drwxr-x---  2 testuser   testuser   4096 Nov  1 19:17 testuser
    //т.е. дос=машний каталог все таки создается

2.2.21
Найдите в /etc/passwd учетные записи, для которых в качестве
командной оболочки указаны nologin и false. Определите полные пути к этим
программам в вашей системе. Выясните их назначение.
ilia@test:~$ getent passwd | grep -E '/nologin|/false'
ilia@test:~$ which nologin false

NOLOGIN
Назначение: Специально разработанная «оболочка-приманка». При попытке входа она выводит понятное сообщение (например, "This account is currently not available.") и затем завершается, явно сообщая пользователю, что учетная запись отключена .
Особенность: Обычно она включена в файл /etc/shells, поэтому считается «легальной» оболочкой некоторыми службами (например, FTP), что позволяет использовать ее для сценариев «только FTP, без SSH» 
FALSE
Назначение: Стандартная системная утилита, единственная функция которой — немедленный выход с возвратом ненулевого кода состояния (указывающего на неудачу). Она не выводит никакой информации, и при использовании в качестве оболочки вход просто молча завершается .
Особенность: Это не «настоящая» оболочка, обычно ее нет в /etc/shells. Если какая-либо служба (например, FTP) строго проверяет /etc/shells, вход будет отклонен напрямую . Исторически это было распространенным способом блокировки входа, но сейчас обычно рекомендуется nologin, так как он более информативен .
//В моем случае ни одна из облочек не присутствует в /etc/shells

2.2.22
Для обычного пользователя testuser установите оболочку, используемую
в системе для запрета интерактивного входа, например, nologin.
    Попытайтесь: переключиться на этого пользователя с созданием
пользовательского сеанса; запустить отдельную команду от имени этого
пользователя без запуска его обычной интерактивной оболочки.
ilia@test:~$ sudo usermod -s /usr/sbin/nologin testuser
ilia@test:~$ su - testuser 
    //Password: 
    //This account is currently not available.
ilia@test:~$ sudo -u testuser getent passwd labuser 
    //labuser:x:1002:1003::/home/labuser:/bin/bash  //ok

2.2.23
Измените командную оболочку пользователя testuser на /bin/false.
Повторите попытку входа. Сравните поведение /bin/false и nologin.
ilia@test:~$ sudo usermod -s /usr/bin/false testuser
ilia@test:~$ su - testuser 
    //Password: 
    //ilia@test:~$      //ничего не произошло, команда не выполнена

2.2.24
Верните пользователю testuser обычную командную оболочку.
Убедитесь, что интерактивный вход снова возможен.
ilia@test:~$ sudo usermod -s /bin/bash testuser 
ilia@test:~$ getent passwd testuser 
    //testuser:x:1003:1004::/home/testuser:/bin/bash
ilia@test:~$ su - testuser 
    //Password: 
    //testuser@test:~$      //ok

2.2.25
Попробуйте назначить пользователю testuser существующий
исполняемый файл, не являющийся командной оболочкой, после чего
восстановите корректную командную оболочку.
ilia@test:~$ sudo usermod -s /usr/bin/echo testuser //никакого дополнительного вывода
ilia@test:~$ sudo usermod -s /bin/bash testuser 

2.2.26
Создайте системную группу testsystemgroup и обычную группу
testgroup. Сравните назначенные им GID.
ilia@test:~$ sudo groupadd -r testsystemgroup
ilia@test:~$ sudo groupadd testgroup
ilia@test:~$ getent group
    //testsystemgroup:x:989:
    //testgroup:x:1005:

2.2.27
Найдите в /etc/login.defs параметры GID_MIN, GID_MAX,
SYS_GID_MIN и SYS_GID_MAX. Сопоставьте полученные в предыдущем
задании GID с указанными диапазонами.
ilia@test:~$ cat /etc/login.defs | grep -E '\s*(GID_MIN|GID_MAX|SYS_GID_MIN|SYS_GID_MAX)'
    GID_MIN			 1000
    GID_MAX			60000
    #SYS_GID_MIN		  100
    #SYS_GID_MAX		  999


2.2.28
Создайте системного пользователя serviceuser, указав в качестве его
основной группы testsystemgroup. Не создавайте домашний каталог и
назначьте пользователю командную оболочку, запрещающую интерактивный
вход. Проверьте запись пользователя в /etc/passwd.
ilia@test:~$ sudo useradd -r -s /usr/sbin/nologin -g testsystemgroup serviceuser
ilia@test:~$ getent passwd serviceuser 
    serviceuser:x:993:989::/home/serviceuser:/usr/sbin/nologin

2.2.29
От имени пользователя testuser попробуйте выполнить
административную команду через sudo.
ilia@test:~$ su - testuser 
testuser@test:~$ sudo whoami
    testuser is not in the sudoers file.

2.2.30
От имени системного администратора откройте конфигурацию sudoers с
помощью специальной утилиты безопасного редактирования. Добавьте
правило, разрешающее пользователю testuser выполнять от имени root только
команду id. Проверьте, может ли пользователь выполнить разрешенную
команду; может ли он выполнить через sudo другую команду.
ilia@test:~$ sudo visudo
    //дабовить строку:
    //testuser ALL=(root) /usr/bin/id
testuser@test:~$ sudo id    //ok
testuser@test:~$ sudo whoami
    //Sorry, user testuser is not allowed to execute '/usr/bin/whoami' as root on test.

2.2.31
Измените правило так, чтобы пользователь testuser мог выполнять от
имени root две конкретно указанные команды, но не имел остальных
административных полномочий. Проверьте действие ограничения.
ilia@test:~$ sudo visudo
    //изменить строку:
    //testuser ALL=(root) /usr/bin/id, /usr/bin/whoami
ilia@test:~$ su - testuser 
testuser@test:~$ sudo id
    //uid=0(root) gid=0(root) groups=0(root)
testuser@test:~$ sudo whoami
    //root
testuser@test:~$ sudo who
    //Sorry, user testuser is not allowed to execute '/usr/bin/who' as root on test.

2.2.32
Создайте группу testadmins. Настройте sudoers так, чтобы разрешение на
выполнение заданной административной команды предоставлялось не
конкретному пользователю, а всем членам группы testadmins. Добавьте testuser
в эту группу и проверьте результат. Затем удалите его из группы и повторите
проверку.
ilia@test:~$ sudo groupadd testadmins
ilia@test:~$ sudo visudo
    //добавляем строку:
    //%testadmins ALL=(root) /usr/bin/id
ilia@test:~$ sudo usermod -G testadmins testuser
ilia@test:~$ su - testuser
testuser@test:~$ sudo id
    //uid=0(root) gid=0(root) groups=0(root)


2.2.33
Изучите файл /etc/login.defs. Найдите параметры, влияющие на работу
useradd и groupadd.
ilia@test:~$ cat /etc/login.defs
ilia@test:~$ cat /etc/login.defs | grep -E '\s*(useradd)|\s*(groupadd)'
    //а теперь ищем ручками те строки, что нам выдало

MAIL_DIR        /var/mail
#MAIL_FILE      .mail

ERASECHAR	0177
KILLCHAR	025
UMASK		022

GID_MIN			 1000
GID_MAX			60000
#SYS_GID_MIN		  100
#SYS_GID_MAX		  999
# Extra per user group ids
SUB_GID_MIN		   100000
SUB_GID_MAX		600100000
SUB_GID_COUNT		    65536

UID_MIN			 1000
UID_MAX			60000
# System accounts
#SYS_UID_MIN		  100
#SYS_UID_MAX		  999
# Extra per user uids
SUB_UID_MIN		   100000
SUB_UID_MAX		600100000
SUB_UID_COUNT		    65536

USERGROUPS_ENAB yes

2.2.34
Временно измените нижнюю границу диапазона UID обычных
пользователей (UID_MIN). Перед изменением убедитесь, что выбранный
диапазон не пересекается с UID существующих пользователей. Создайте
нового обычного пользователя configuser1 без явного указания UID.
Определите назначенный ему идентификатор. Удалите тестового пользователя
и восстановите исходное значение параметра.
ilia@test:~$ sudo nano /etc/login.defs 
    //меняем на 1005, маскимальный у обычных был 1003
ilia@test:~$ sudo useradd configuser1
ilia@test:~$ getent passwd configuser1
    //configuser1:x:1005:1007::/home/configuser1:/bin/sh, т.е. UID=1005
ilia@test:~$ sudo cp /home/ilia/copy2_ofLogin.devs /etc/login.defs  //откат изменений

2.2.35
Исследуйте влияние параметров SYS_UID_MIN и SYS_UID_MAX.
Временно задайте свободный диапазон системных UID и создайте несколько
системных пользователей sysconfig1, sysconfig2 и sysconfig3. Определите
назначенные им UID и порядок выбора идентификаторов. Удалите созданные
учетные записи и восстановите исходную конфигурацию.
ilia@test:~$ sudo nano /etc/login.defs
    //#SYS_UID_MIN		  300
    //#SYS_UID_MAX		  333   //они остались закомментаренными
ilia@test:~$ sudo useradd -r sysconfig1
ilia@test:~$ sudo useradd -r sysconfig2
ilia@test:~$ sudo useradd -r sysconfig3
ilia@test:~$ getent passwd sysconfig1 sysconfig2 sysconfig3
    sysconfig1:x:992:988::/home/sysconfig1:/bin/sh
    sysconfig2:x:990:987::/home/sysconfig2:/bin/sh
    sysconfig3:x:989:986::/home/sysconfig3:/bin/sh  
        //ничего не изменилось, выбор UID выбирается начиная с максимального, подряд, пропуская занятые
ilia@test:~$ sudo userdel sysconfig1
ilia@test:~$ sudo userdel sysconfig2
ilia@test:~$ sudo userdel sysconfig3
ilia@test:~$ sudo nano /etc/login.defs  //раскомментируем нужные параметры
ilia@test:~$ sudo useradd -r sysconfig1
ilia@test:~$ sudo useradd -r sysconfig2
ilia@test:~$ sudo useradd -r sysconfig3
ilia@test:~$ getent passwd sysconfig1 sysconfig2 sysconfig3
sysconfig1:x:333:333::/home/sysconfig1:/bin/sh
sysconfig2:x:332:332::/home/sysconfig2:/bin/sh
sysconfig3:x:331:331::/home/sysconfig3:/bin/sh
    //они выбираются в обратном порядке, подряд, начиная с максимального
ilia@test:~$ sudo cp /home/ilia/copy2_ofLogin.devs /etc/login.defs

2.2.36
Исследуйте влияние параметров GID_MIN и GID_MAX. Временно
измените диапазон идентификаторов обычных групп, создайте группу
configgroup1 и определите назначенный ей GID. Удалите группу и
восстановите исходные значения параметров.
ilia@test:~$ sudo nano /etc/login.defs 
    //GID_MIN   1200
    //GID_MAX   1210
ilia@test:~$ sudo groupadd configgroup1
ilia@test:~$ getent group configgroup1 
    configgroup1:x:1200:
ilia@test:~$ sudo groupdel configgroup1 
ilia@test:~$ sudo cp /home/ilia/copy2_ofLogin.devs /etc/login.defs

2.2.37
Повторите предыдущий эксперимент для параметров SYS_GID_MIN и
SYS_GID_MAX. Создайте несколько системных групп и определите порядок
назначения им GID. Удалите созданные группы и восстановите исходную
конфигурацию.
ilia@test:~$ sudo nano /etc/login.defs 
    //SYS_GID_MIN   600
    //SYS_GID_MAX   777
ilia@test:~$ sudo groupadd -r confgroup1
ilia@test:~$ sudo groupadd -r confgroup2
ilia@test:~$ sudo groupadd -r confgroup3
ilia@test:~$ getent group confgroup1 confgroup2 confgroup3
    confgroup1:x:777:
    confgroup2:x:776:
    confgroup3:x:775:
    //они выбираются в обратном порядке, подряд, начиная с максимального
ilia@test:~$ sudo groupdel confgroup1
ilia@test:~$ sudo groupdel confgroup2
ilia@test:~$ sudo groupdel confgroup3
ilia@test:~$ sudo cp /home/ilia/copy2_ofLogin.devs /etc/login.defs 

2.2.38
Найдите параметр CREATE_HOME в /etc/login.defs и определите его
текущее значение. Установите значение, при котором домашние каталоги
создаются автоматически, и создайте обычного пользователя homeuser1 без
явного указания необходимости создания домашнего каталога. Проверьте
наличие домашнего каталога. Измените значение параметра на
противоположное, создайте пользователя homeuser2 и повторите проверку.
Удалите созданных пользователей и восстановите исходное значение
параметра.
ilia@test:~$ grep -E '\s*#?(CREATE_HOME)' /etc/login.defs 
    //ничего, этого параметра нет
ilia@test:~$ sudoedit /etc/login.defs
    //вписываем CREATE_HOME yes
ilia@test:~$ sudo useradd homeuser1
ilia@test:~$ getent passwd homeuser1 
    homeuser1:x:1006:1008::/home/homeuser1:/bin/sh
ilia@test:~$ ls -la /home/
    drwxr-x---  2 homeuser1  homeuser1  4096 Nov  1 23:43 homeuser1
ilia@test:~$ sudoedit /etc/login.defs
    //заменяем на CREATE_HOME no
ilia@test:~$ sudo useradd homeuser2
ilia@test:~$ getent passwd homeuser2
    homeuser2:x:1007:1009::/home/homeuser2:/bin/sh
ilia@test:~$ ls -la /home/
    //нет соответствующей директории
ilia@test:~$ sudo userdel homeuser1
ilia@test:~$ sudo userdel homeuser2
ilia@test:~$ sudo cp /home/ilia/copy2_ofLogin.devs /etc/login.defs 

2.2.39
Проверьте, распространяется ли действие CREATE_HOME на
системные учетные записи. При включенном автоматическом создании
домашних каталогов создайте системного пользователя syshome1 без
дополнительных параметров и проверьте наличие его домашнего каталога.
Затем создайте системного пользователя syshome2 с явным указанием
необходимости создать домашний каталог. После проверки удалите обе
учетные записи.
ilia@test:~$ sudoedit /etc/login.defs
    //вставляем CREATE_HOME yes
ilia@test:~$ sudo useradd -r syshome1
ilia@test:~$ sudo useradd -r -m syshome2
ilia@test:~$ ls -la /home/
    drwxr-x---  2 syshome2   syshome2   4096 Nov  1 23:49 syshome2
    //для первого домашнего каталога нет, значит параметр не влияет
ilia@test:~$ sudo userdel -r syshome1
ilia@test:~$ sudo userdel -r syshome2


2.2.40
Исследуйте параметры UMASK и HOME_MODE в /etc/login.defs.
Создайте тестового пользователя и определите права доступа его домашнего
каталога. Временно измените соответствующий параметр и создайте другого
пользователя. Сравните права доступа обоих домашних каталогов. Удалите
тестовые учетные записи и восстановите исходные значения.
ilia@test:~$ sudo useradd -m umasktest1
ilia@test:~$ ls -l /home
    drwxr-x---  2 umasktest1 umasktest1 4096 Nov  2 00:23 umasktest1
ilia@test:~$ sudoedit /etc/login.defs
    //изменим umask 022 на umask 072
ilia@test:~$ sudo useradd -m umasktest2
ilia@test:~$ ls -l /home
    drwxr-x---  2 umasktest1 umasktest1 4096 Nov  2 00:23 umasktest1
    drwxr-x---  2 umasktest2 umasktest2 4096 Nov  2 00:26 umasktest2
    //права не изменились, т.к. в приоритете работает HOME_MODE 750
ilia@test:~$ sudoedit /etc/login.defs    //закомментируем HOME_MODE
ilia@test:~$ sudo useradd -m umasktest3
ilia@test:~$ ls -ls /home/
    4 drwx---r-x  2 umasktest3 umasktest3 4096 Nov  2 00:37 umasktest3
    //теперь UMASK отработал
ilia@test:~$ sudoedit /etc/login.defs    //включим HOME_MODE и установим его 733
ilia@test:~$ sudo useradd -m umasktest4
ilia@test:~$ ls -ls /home/
    4 drwx-wx-wx  2 umasktest4 umasktest4 4096 Nov  2 00:39 umasktest4
    //отработал HOME_MODE
ilia@test:~$ sudo userdel -r umasktest1
ilia@test:~$ sudo userdel -r umasktest2
ilia@test:~$ sudo userdel -r umasktest3
ilia@test:~$ sudo userdel -r umasktest4
ilia@test:~$ sudo cp /home/ilia/copy2_ofLogin.devs /etc/login.defs

2.2.41
Исследуйте параметр USERGROUPS_ENAB. Определите его текущее
значение. Создайте нового пользователя без явного задания основной группы и
установите, была ли автоматически создана группа с таким же именем.
Измените значение параметра и повторите те же действия с другим
пользователем.
ilia@test:~$ cat /etc/login.defs | grep -E '\s*USERGROUPS_ENAB'
    USERGROUPS_ENAB yes
ilia@test:~$ sudo useradd usgr1
ilia@test:~$ getent group usgr1
    usgr1:x:1008:
ilia@test:~$ sudoedit /etc/login.defs   // заменяем на USERGROUPS_ENAB no
ilia@test:~$ sudo useradd usgr2
ilia@test:~$ getent group usgr2
    //ничего, такой группы нет

2.2.42
Измените командную оболочку, назначаемую новым пользователям по
умолчанию. Создайте пользователя defaultuser1 без явного задания оболочки и
проверьте его запись в /etc/passwd.
ilia@test:~$ sudoedit /etc/default/useradd  //меняем на /usr/bin/rbash
ilia@test:~$ sudo useradd defaultuser1
ilia@test:~$ getent passwd defaultuser1 
    defaultuser1:x:1008:100::/home/defaultuser1:/usr/bin/rbash

2.2.43
Измените базовый каталог, относительно которого по умолчанию
формируются пути домашних каталогов новых пользователей. Создайте
пользователя defaultuser2 и определите его домашний каталог.
ilia@test:~$ sudoedit /etc/default/useradd //раскомментируем HOME=/home и заменим на HOME=/HOME/ilia
ilia@test:~$ sudo useradd -m defaultuser2
ilia@test:~$ ls -l /home/ilia/
    drwxr-x---  2 defaultuser2 users     4096 Nov  2 00:54 defaultuser2
ilia@test:~$ sudo userdel -r  defaultuser2
ilia@test:~$ sudo userdel -r  defaultuser1
ilia@test:~$ sudo cp /home/ilia/copy2_ofLogin.devs /etc/login.defs