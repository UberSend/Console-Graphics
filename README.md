This program renders an animated rotating triangle filled with a smooth color gradient (red to green to blue)
directly in the console using ANSI escape sequences to set the background color of each character cell via \033[48;2;R;G;Bm.
Each frame is assembled in a buffer and printed with a single printf call to reduce flicker. 
