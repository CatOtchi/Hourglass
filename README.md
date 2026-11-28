# Hourglass

I found the International Obfuscated C Code Contest a while back while scrolling through YouTube. I wanted to try it, but I didn't know enough C to make anything like that yet. I had a go after I'd spent some more time with C in class.

My first idea was a fluid sim, but Yusuke Endoh had already made a really good one in ASCII. I was messing around with Powder Toy at the time and realized that it was conceptually simple enough to probably fit within IOCCC specification, which is how this project was born. <img src="https://cdn.7tv.app/emote/01HMBMJPV0000D32KQCYBK4S1D/1x.webp" alt="aga" width="22"> [Endoh's 2012 entry](https://www.ioccc.org/2012/endoh1/)

You get an empty box and some brushes. Water a few seeds and they'll grow into wood. You can set that on fire, or draw a wire and use a spark to set off a pile of powder. Put some sand nearby if you want to see the blast throw it around. 

## Running it

```sh
make run
```

You'll need GNU make, a C compiler (GCC or Clang), and the curses development files. Use a UTF-8 terminal with 256 colors and at least 80 columns and 24 rows (ie any modern tty). On Windows with WSL, run `wsl make run`.

| Key | What it does |
| --- | --- |
| WASD | Move the cursor |
| Space | Turn the brush on or off. It stays on as you move. |
| 0–9 | Pick a brush |
| Tab | Switch to the other set of brushes |
| P / N | Pause or resume / advance one step while paused |
| F / C / Q | Flip the board / clear it / quit |


## How it works

The big string near the top of the file is where I put the rules for what happens when two materials touch. The string is then interprreted by a function which pases both materials into it, and decodes the string to figure out what actiosn to take. 

For example, sand is 4 and lava is 5. `T(4,5)` gives you `C` (67). The bottom five bits are 3, so the game XORs 4 with 3 and gets 7, which is glass. Going the other way, `T(5,4)` gives you a space (32). Its bottom five bits are zero, so the lava stays lava. The bits above that give you 1, so it's a one-in-one chance of happening .

There's other stuff in that string too. If you look up a material against itself, you get its color and how it moves. The brush names are in there, but you have to read every 37th character and wrap around at the end to see them.

My favorite little C trick is that `p[i]` and `p(i)` are on the same line. `p[i]` reads the pressure in a cell and `p(i)` picks the color to draw there. The preprocessor only sees a macro call if there's a parenthesis after the name, so I got to call both of them `p`.

Using all these optimizations I got `prog.c` down to 4,865 bytes on disk and 2,479 by the IOCCC's count. That's 24 net bytes to spare compared to the limit. <img src="https://cdn.frankerfacez.com/emote/720647/animated/1" alt="peepoClap" width="22"> [IOCCC size rules](https://www.ioccc.org/next/rules.html#rule-2---size-restrictions)

## A glass AND gate

Since I'm a sucker for digital logic, I couldn't help turning sparks and a piece of glass into an AND gate. I wouldn't be surprised if you could make the whole thing Turing-complete with an infinite board, but I haven't tried taking it that far (I'm lazy). <img src="https://cdn.frankerfacez.com/emote/738169/1" alt="BoyKisser" width="22">

To actually make an AND gate, make a piece of glass by placing lava and cooling it. Then attach metal above and below said glass. If sparks reach the glass from both above and below on the same tick, any metal connected to the right or left of the glass will also receive a pulse. If only the top or bottom gets a pulse, the horizontal attachments won't.

---

![CatOtchi forum signature](https://raw.githubusercontent.com/CatOtchi/CatOtchi/main/assets/forum-signature.png)
