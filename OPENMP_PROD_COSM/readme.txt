To build the project using gcc 12.2 (the version I'm running),
run the command 'bash build.sh'.

Then run the program with this command, 'omp_pc filesToTokenize/*'.

This will tokenize the three files provided and write their tokens
to stdout and give a total count at the end to verify that they 
were tokened correctly.

The total tokens in the files are 80 in a.txt, 120 in b.txt,
and 136 in c.txt, bringing the total amount in all 3 files 
to 336 tokens.

I have limited the total number of threads to 64 and the max amount
of characters in a line to 2048. I believe these to both be a generous
amount of resources for the program to use.