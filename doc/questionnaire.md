## Questionnaire d’exploration de Nachos (travail à la maison)
Sont consignées ici quelques questions pour vous aider à rentrer dans le code de Nachos.
Les réponses aux questions s’obtiennent en lisant (et relisant) ce document, le code source de
Nachos, et les pages html générées automatiquement à partir du code source de Nachos.
Un moyen simple pour explorer le source est d’utiliser la commande grep qui recherche une
chaîne dans un fichier ou ensemble de fichiers (faire man grep).

test
### Mécanisme d’appel système

#### Lister de manière exhaustive, en expliquant, les fichiers et fonctions/méthodes impliqués dans l’exécution d’un programme utilisateur qui nécessite un appel au système :
1. en mode utilisateur (avant d’entrer en mode noyau).
- Le programme utilisateur exécute une instruction déclenchant un appel système (ex: `syscall` en assembleur).
- Dans Nachos, les appels système sont définis dans `test/hello.c` et utilisent des fonctions de la bibliothèque utilisateur.
- L'instruction `syscall` provoque un trap (interruption logicielle) qui passe en mode noyau.

2. en mode noyau (quand on s’exécute en mode noyau).
- L'interruption est gérée par `exception.cc`, plus précisément dans èxceptionHandler()`, qui identifie le type d’appel système.
- Ensuite, la fonction correspondante (ex: `SysCall_Exec`, `SysCall_Write`, etc.) est appelée depuis `syscall.h`.
- Le noyau exécute l’opération demandée et retourne en mode utilisateur.

#### On pourra par exemple regarder le programme utilisateur test/hello.c, qui se contente d’afficher un message sur la console.
### Gestion de threads et de processus
1. Indiquer ce qui doit être sauvegardé lors d’un changement de contexte.
- Registres du processeur (état du thread en cours).
- Pointeur de pile et registre de programme.
- Espace mémoire (segment de code, données, pile si nécessaire).

2. Quelle variable est utilisée pour mémoriser la liste des threads prêts à s’exécuter ? Est-ce que le thread élu (actif) appartient à cette liste ? Comment accéder à ce thread ?
- C'est `readyList` dans `scheduler.cc`.
- Le thread actif **n’appartient pas** à cette liste.
- Le thread en cours d’exécution est pointé par `currentThread`.

3. A quoi sert la variable g_alive ? Quelle est la différence avec le champ readyList de l’objet g scheduler ?
- `g_alive` suit **tous les threads actifs**, qu’ils soient exécutables ou bloqués.
- `readyList` ne contient que les threads **prêts à être exécutés**.

4. Comment se comportent les routines de gestion de listes vis à vis de l’allocation de mémoire ? Est-ce qu’elles se chargent d’allouer/désallouer les objets chaînés dans la liste ? Pourquoi ?


5. A quel endroit est placé un objet thread quand il est bloqué sur un sémaphore ?
- Il est placé dans une **file d’attente associée au sémaphore**, en attendant d’être réveillé par un `V()`.

6. Comment faire en sorte qu’on ne soit pas interrompu lors de la manipulation des structures de données du noyau ?
- Désactiver les interruptions avec `Interrupt::Disable()`.
- Réactiver avec `Interrupt::Enable()` une fois l’opération terminée.

7. A quoi sert la méthode SwitchTo de l’objet g scheduler ? Quel est le rˆole des variables thread context et simulator context de l’objet thread ? Que font les méthodes SaveSimulatorState et RestoreSimulatorState ? Que devront (à terme) faire les méthodes SaveProcessorState et RestoreProcessorState de l’objet thread ?
- `SwitchTo(Thread *nextThread)` effectue un **changement de contexte** vers `nextThread`.
- `thread_context` contient l’état du thread en cours.
- `simulator_context` sauvegarde l’état de l’émulateur.
- `SaveSimulatorState()` et `RestoreSimulatorState()` gèrent la simulation du matériel.
- `SaveProcessorState()` et `RestoreProcessorState()` devront sauvegarder/restaurer l’état du processeur lors d’un changement de thread.

8. Expliquer l’utilité du champ type de tous les objets manipulés par le noyau (sémaphores, tâches, threads, etc.).
- Il sert à identifier les types d’objets pour éviter les erreurs d’utilisation.
- Exemple : s’assurer qu’un sémaphore n’est pas utilisé comme un thread.

### Environnement de développement
1. Lister les outils offerts par Nachos pour la mise au point des programmes utilisateur.
Comment par exemple visualiser toutes les opérations effectuées par la machine RISC-V émulée ?
- Messages de **debug** (`DEBUG()` dans `utility.h`).
- Mode **verbose** activé avec `-d`.
- Traces des instructions avec `machine->DumpState()`.
- Pour visualiser l’exécution, utiliser les fichiers de log.

2. Peut-on utiliser l’utilitaire gdb pour mettre au point le code de Nachos ?
- Oui, `gdb` peut être utilisé pour **déboguer le noyau de Nachos**, en le lançant sur l’exécutable compilé.

3. Peut-on utiliser gdb pour mettre au point les programmes utilisateur ?
- **Non directement**, car ils s’exécutent sur l’émulateur de Nachos.
- Il faut **insérer des traces** (`printf` ou `DEBUG()`) dans `exception.cc` pour suivre leur exécution.
