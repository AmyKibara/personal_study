#ifndef STRATEGY_H
#define STRATEGY_H

enum MouseState {
    STATE_IDLE,
    STATE_CALIBRATE,
    STATE_SEARCH_FLOODFILL,
    STATE_SEARCH_PCA,
    STATE_SEARCH_A_STAR,
    STATE_SPEED_RUN,
    STATE_DOWNLOAD_DATA
};

#ifdef __cplusplus
extern "C" {
#endif

void strategy_main(void);
void handle_button(void);

#ifdef __cplusplus
}
#endif

#endif