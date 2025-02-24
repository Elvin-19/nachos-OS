## Questionnaire d’exploration de Nachos (travail à la maison)  
Ce questionnaire vise à aider à explorer le code de Nachos. Les réponses s’obtiennent en lisant ce document, le code source de Nachos, et les pages HTML générées automatiquement à partir de ce dernier.  
Un bon outil pour l’exploration est `grep`, qui permet de rechercher une chaîne dans un fichier ou un ensemble de fichiers (`man grep`).  

### Mécanisme d’appel système  

#### Lister de manière exhaustive, en expliquant, les fichiers et fonctions/méthodes impliqués dans l’exécution d’un programme utilisateur qui nécessite un appel système  

1. **En mode utilisateur (avant d’entrer en mode noyau)**  
   - Le programme utilisateur exécute une instruction déclenchant un appel système.  
   - Dans Nachos, les appels système sont définis dans le répertoire `userlib` (`libnachos.cc`, `libnachos.h`).  
   - L’instruction `syscall` provoque une interruption logicielle qui passe en mode noyau.  

2. **En mode noyau (quand on s’exécute en mode noyau)**  
   - L’interruption est gérée dans `exception.cc`, via la fonction `ExceptionHandler()`, qui identifie le type d’appel système.  
   - Ensuite, la fonction correspondante (ex. `SysCall_Exec`, `SysCall_Write`) est appelée.  
   - Le noyau exécute l’opération demandée et retourne en mode utilisateur.  

#### Exemple  
Regarder le programme utilisateur `test/hello.c`, qui affiche un message sur la console.  

---

### Gestion de threads et de processus  

1. **Indiquer ce qui doit être sauvegardé lors d’un changement de contexte.**  
   - Registres du processeur (état du thread en cours).  
   - Pointeur de pile et registre de programme.  
   - Espace mémoire (segment de code, données, pile si nécessaire).  

2. **Quelle variable est utilisée pour mémoriser la liste des threads prêts à s’exécuter ? Est-ce que le thread élu (actif) appartient à cette liste ? Comment accéder à ce thread ?**  
   - `readyList` dans `scheduler.cc`.  
   - Le thread actif n’appartient pas à cette liste.  
   - Le thread en cours est référencé par `currentThread`.  

3. **À quoi sert la variable `g_alive` ? Quelle est la différence avec `readyList` ?**  
   - `g_alive` suit tous les threads actifs, même ceux qui sont bloqués.  
   - `readyList` ne contient que les threads prêts à être exécutés.  

4. **Comment se comportent les routines de gestion de listes vis-à-vis de l’allocation de mémoire ?**  
   - Elles ne gèrent pas automatiquement l’allocation/désallocation des objets chaînés.  
   - C’est au programmeur de s’assurer que la mémoire est correctement libérée.  

5. **Où est placé un thread lorsqu’il est bloqué sur un sémaphore ?**  
   - Il est placé dans une file d’attente associée au sémaphore en attendant d’être réveillé.  

6. **Comment éviter d’être interrompu lors de la manipulation des structures de données du noyau ?**  
   - Désactiver les interruptions avec `Interrupt::Disable()`.  
   - Réactiver avec `Interrupt::Enable()` après modification.  

7. **Rôle de `SwitchTo()` et des méthodes `SaveProcessorState()` / `RestoreProcessorState()` ?**  
   - `SwitchTo(Thread *nextThread)` effectue le changement de contexte.  
   - `SaveProcessorState()` et `RestoreProcessorState()` sauvegardent et restaurent l’état du processeur.  

8. **À quoi sert le champ `type` des objets du noyau ?**  
   - Il permet d’identifier les types d’objets (sémaphores, threads, etc.) et d’éviter des erreurs d’utilisation.  

---

### Environnement de développement  

1. **Quels outils offre Nachos pour le débogage ?**  
   - Messages de debug (`DEBUG()` dans `utility.h`).  
   - Mode verbose avec `-d`.  
   - Traces des instructions avec `machine->DumpState()`.  
   - Utilisation de fichiers logs.  

2. **Peut-on utiliser `gdb` pour déboguer Nachos ?**  
   - Oui, `gdb` peut être utilisé pour déboguer le noyau.

3. **Peut-on utiliser `gdb` pour les programmes utilisateur ?**  
   - Non directement, car ils s’exécutent sur un processeur émulé.  
   - Il faut ajouter des traces (`printf`, `DEBUG()`) dans `exception.cc`.  
