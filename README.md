A key concept in compression is overhead. For very small files, the Huffman tree (the "dictionary" needed for decompression) can be larger than the savings from compression, resulting in a slightly larger file.

However, for large files, this overhead becomes negligible and the algorithm's power is evident. The screenshot below shows the results of compressing both a small text file and a much larger version of the same file.

![Screenshot of compression results](results.jpeg)
