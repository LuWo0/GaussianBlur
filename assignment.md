# Exercise: 
 
Dynamic scheduling or parallel workers with 2-step Gaussian Blur.
The Program: 
 
./GaussianBlur [n] [c] [bmp]
Have a bitmap. Perform Gaussian Blur. Use [c] parallel workers. Perform the blur [n] 
times.
Assign one row (!) per worker. Whatever worker is done first does the next available 
row until the bitmap is done.
 
# Howto: 
 
• Write your own mutex.
• Write a gather function.
• Use it for the shared variable “next_row”
• If next_row == height, then end the workers, save the result and end the program. 
• The programs outline is this:

Load bmp
Spawn [c] workers
Workers draw dynamically from each row and perform Gaussian Blur 
HORIZONTALLY.
Gather()
Workers draw dynamically from each row and perform Gaussian Blur VERTICALLY.
Gather() or join().
Save BMP.
• Measure the time for the operation and print it!
Gaussian Blur
Horizontal or vertical, use this:
new pixel color of pixel p[i] (yeah in reality you have B,G,R, but for understanding I write 
p[i]):
p[i] = p[i] * 0.22508352 
+ p[i +1] *(0.11098164) + p[i +2] *(0.01330373) + p[i +3] *(0.00038771)
+ p[i -1] *(0.11098164) + p[i -2] *(0.01330373) + p[i -3] *(0.00038771);
The factors follow a Gauss curve!
Multiple applications of this algorithm leads to more blur!
