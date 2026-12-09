DD1324 Final Project - Zipper and ASCII viewer for pgm images

OVERVIEW
zipper/  Reads a plain pgm (P2) image, compresses the grey values with
         Run-Length Encoding (RLE) and writes <input>.zip
         (format: width, height, number of sequences, then "length value" pairs).
viewer/  Reads the compressed file, decodes it into a 2D array, downscales it
         with a scale factor given on the command line and prints it as ASCII art.

HOW TO COMPILE AND RUN
Zipper:
  cd zipper
  make
  ./zipper saturn.ascii.pgm          (creates saturn.ascii.pgm.zip)
Viewer:
  cd viewer
  make
  ./viewer saturn.ascii.pgm.zip 8    (second argument = scaling factor)
Put the pgm / zip file in the same folder you run the program from (or give a path).
Use "make clean" to remove the executables.

ARCHITECTURE
zipper.c / zipper.h
  main()           command line handling, opens files, builds the .zip name with strcat
  readheader()     skips magic number and comment, reads width, height and maxval
  arraycreate()    dynamically allocates a height x width array (pointer array + rows)
  arrayfill()      reads the grey values from the pgm file into the array
  arraydisplay()   prints the array (debugging only)
  countsequences() first pass: counts the number of RLE sequences
  compress()       writes the header, then the (length, value) pairs
  arrayfree()      frees all rows, then the pointer array
viewer.c / viewer.h
  main()           checks arguments (prints usage on error), reads width/height/tuples,
                   allocates the full and the scaled array, calls the functions below
  decode()         reads (repetitions, value) tuples and fills the array row by row
  scaleimage()     takes every scaling_factor:th pixel in both directions
  printascii()     maps grey value / 25 to one of 11 characters and prints it
  arrayfree()      frees the arrays

COMPRESSION QUESTIONS
1. Compression rate (compressed size / original size, in bytes):
   saturn.ascii.pgm:     1264988 -> 870252   ratio 0.69 (about 31 % smaller)
   baboon.ascii.pgm:     1258676 -> 1471806  ratio 1.17 (about 17 % LARGER)
   mountain.ascii.pgm:   1264993 -> 1472301  ratio 1.16 (about 16 % LARGER)
   mona_lisa.ascii.pgm:   360397 -> 337769   ratio 0.94 (about 6 % smaller)
   RLE only helps when the image has long runs of identical grey values.
   Saturn has a large black background, so it compresses well. Baboon and
   mountain are full of noise and texture, so most runs have length 1. Every
   such pixel is then stored as two numbers ("1 value") instead of one, which
   makes the file larger than the original.

2. Ways to improve the compression:
   - Write the file in binary instead of text (a count and value fit in 1-2 bytes
     instead of up to 8 characters).
   - Use a smarter code than RLE, e.g. Huffman or LZ77/LZ78 (what real zip does).
   - Store differences between neighbouring pixels (delta coding) before RLE,
     or quantize the grey levels (lossy) so that longer runs appear.
   - Avoid encoding runs of length 1 as two numbers (e.g. mark only repeated values).
