pieces = ["black_pawn.png", "black_rook.png", "black_knight.png", "black_bishop.png", "black_queen.png", "black_king.png", "white_pawn.png", "white_rook.png", "white_knight.png", "white_bishop.png", "white_queen.png", "white_king.png"]

import cv2

def make_bitmap():
  file = open("bitmap.h", "w")
  for piece in pieces:
      print(piece)
      img = cv2.imread(piece)
      # Downsize to 40x40 with anti-aliasing
      img = cv2.resize(img, (40, 40), interpolation=cv2.INTER_AREA)
      pixels = []
      for row in img:
        for pixel in row:
          pixels.append(pixel[0])
          
      # Convert to RLE format: a list of {count, value, count, value...}
      rle = []
      count = 1
      for i in range(1, len(pixels)):
        if pixels[i] == pixels[i - 1]:
          count += 1
        else:
          rle.append(count)
          rle.append(pixels[i - 1])
          count = 1
      rle += [0]
      file.write("const static int " + piece.split(".")[0] + "[] = {" + ", ".join(map(str, rle)) + "};\n")
        
make_bitmap()