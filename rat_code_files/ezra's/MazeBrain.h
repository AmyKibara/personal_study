/*
 * This is the bridge header between the C hardware firmware and the C++ maze algorithms.
 * It exposes the master strategy function to main.c.
 */
#ifndef MAZE_BRAIN_H
#define MAZE_BRAIN_H
#ifdef __cplusplus
extern "C" {
    #endif
//The main entry point for the Micromouse high-level logic.
// This will be called once from the infinite while(1) loop in main.c
void run_micromouse_strategy(void);
#ifdef __cplusplus
}
#endif
#endif //MAZE_BRAIN_H