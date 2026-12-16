//
// copy protection script for Their Finest Hour
//

// copy protection screen ID string
ID_STRING_RGN = BwNIU@@K4
ID_STRING_COLOR = $(ID_STRING_COLOR_$(CPID))
ID_STRING_COLOR_4COL = 1
ID_STRING_COLOR_16COL = 11
ID_STRING_COLOR_EGA = 0xbb

// call sign string
CALL_STRING_RGN = Bwagp@@jN
CALL_STRING_COLOR = $(CALL_STRING_COLOR_$(CPID))
CALL_STRING_COLOR_4COL = 3
CALL_STRING_COLOR_16COL = 15
CALL_STRING_COLOR_EGA = 0xff

// current radio tune: num|@|num|@|num
TUNE_STRING_RGN = BzNvD@axm
TUNE_STRING_COLOR = $(TUNE_STRING_COLOR_$(CPID))
TUNE_STRING_COLOR_4COL = [ 1, 3, 2 ]
TUNE_STRING_COLOR_16COL = [ 11, 15, 13 ]
TUNE_STRING_COLOR_EGA = [ 0xbb, 0xff, 0xdd ]

// shield image
SHIELD_MATCH_RGN = B0NTN8NgA
SHIELD_MATCH_FP = [[[,
    // CGA versions
    wwcr6em9YHP3KEoHU#FTB9P1YVgSz7IRXPyOkwT0x#hCHOr56mX8hT = 1
    heP66d0FvFz1NASLU80Iaqv3VRA3T56DBVqOS2srR#1PK9z7nIexBT = 2
    We@02dJiBYf1tgru08wEaVj1w2DyX7B5vxaMokTmB#@PNxj7Kg0jZT = 3
    Qq@bud05BVH2nAG44@tFuRn2wZ1on5xTtaWPBk2qx#OMjiP6d3N0xT = 4
    JCMBydhWgVz23DFuU@wUIRn2q7ktX4x7YUiPMuEwt9G9ge@71CEk1Q = 5
    IlLKWe93HGb12ZtLU8VbhSz1#5dsz5YkvhyMJmCkt#X3naD6B#x0FT = 6
    SexpudIP#rL1qUR3U88kUMz1#zSI@6uOZyqMKI2yR#dV4ET6R1j5hQ = 7
    cew6KeANYOv2dfTAs8J3YFP2m3IiD5I#ot6P8W5m5#OoCdv5UO@A9T = 8
    Ukv6edSu17L1WAYzI8OMywj1bLrb75D4@mSPNDRjB#J3SOf6PTZ4FT = 9
    lxpo#d#Z##v38tgiA8zhhfH3#ZXHn66iGbWMNx2D9#XtBAL7ma8hRT = 10
    a@4wee2pVYz20epXg8k8rgH2MU#Er5FURUOMhra5d#LbAVj6Ef8iBT = 11
    TzBF#eU4W1f2E3jWk9kjcJP2tus4v5iL39CP2#YP599Vmln6UNXs5Q = 12
    HxOt2dmqH6z22qeUs@Q1MS32VXg9P5dUNciPrS499#nddBT6nATm1T = 13
    rZNU#cpyAhb1bJ7lA#383nv3ADiMf6CrfISOIPhOp#2pJjz6qI6WRT = 14
    rN2@eeGl7SL11cybM@b7#MD24IMR@6rh4eWMelrht#lI7eP6VvPOhR = 15

    // Tandy/VGA versions
    xaideexsLHHxPeVec4ruwAL1sTz@P9IZHGCI51a0B2Lp2JD5ZDHexb = 1
    #2DdeZbzarjyy1S#4rOEI6jk#zvKrsUwbWGIqSE9B22Wo5b9ogYLpb = 2
    0L29#RniVmj1HGTMQ0orZXP1Kky7D9gnp8yEK7KV1#pbWBf9GXcUFb = 3
    lmMkuQ0EUIz7K#L@YyInSZ77SPbXf5P#Zv#CwpiS120TCEn3SsRshb = 4
    DfNuqRQZlmH6dFE#gzULC036C08cfwTzxiODcijLhxmKZPX9gpGrNc = 5
    qtSVmezxFF@9IpMsM0VM2Qz1Ct2C7xCUfHWEtJGWB23V15T#J37@Bb = 6
    cLneaZJs5FnyueAJA7GINujyU@RP@3zYPUmMNvAst5G64mv#Rj5f1U = 7
    1J6kyWD#jZz7FcSzc0Vgn3n7OEktb5VcPrSCGj1gZ2MoMBr5b4QiRb = 8
    I9v5aZUzujvyOAj8U7uIDwDy#njPP5ElzqWLvN4XB2BYkOP#HwH4Rb = 9
    cVgYORwQd6PxGHADw8BTMqzxWOE@@2JAfbyMQWbOp2USk4n9ZoYplb = 10
    opANaWQpyGX6YxXxM07dx7@61Tmsb5N2BzuM5q6Y52jzK33215J4Zb = 11
    KXTSqgQ#@aL7Q8R8QCMvjmD7tAPXb5dDewSCSRMtNw@BGr73i1y2ld = 12
    1hUsuR146636#Wi5Uzr41an6OVIy3x6YPieDmSRPR#0G6i32n9oxlb = 13
    1JQu6aiUMdnytaJzY4mJ01Lx5hD9H#nshVyIHi7ul2k92Ef#V2SuJb = 14
    xWm6Ge9pEE@1uOwWgzKBYHf6iLZqH2cjdOKMBS4AZ#CDQ6X2ZkAJlX = 15

    // EGA versions (dithered)
    qgOyGeuGFsHxKQ4Ww4Mfm8X1bovcX95XhwSIsFU6V2PB7tH5#SSfdb = 1
    45NGGZAaz@zybqNH00MqWXD3ApFqf@pXltiIYh@N92Xkw6v9F9O5db = 2
    XEKvGRztjp@18RQaA0lEIkH13qgKn9Uk5yGECNRj1#1cydf97e6IRb = 3
    eYP8aQwRhDH7hyksgy78rRz7RCwsD5CbinuC92mxN2gQFxf39q2zRb = 4
    @Ljk6RpeATD6D@aXQz@vnyD6ryRyDwoFACSD7d525xVMPb39dC@t1c = 5
    eG3sOexKJR79xuBvY01mBnz1Snhq7xMNz8GE5NM7V2bbkvr#ig7elb = 6
    nfiqmZewwunyBbR4c7uy6lvynZ3CH3zbx9uM3Q3515SpRtr#6HM4JU = 7
    nMSIKWO1ffX7mN7j809WY0n7vsdav5k4rgWC6WLs12GlqF75wiOqxb = 8
    LYWA#ZsPFyjyX4nkk7HL10ryE3Op75sgy@uL@26S120wtzb#783uJb = 9
    #A@wWRj15FzxqfGXI8VIFC7x9@LZ@2mJ1PWMzZgyx2LaBNf9Wae3pb = 10
    dKT1WWgqboL6glIuU0f0iAD6QUQWz5pNeomMdK1st2Ma@e72QeB8tb = 11
    QkXPSdBdnWr7aZqQ80vV0SP7EKQ6b5D46BGCv3FQ9weihQH34k31hd = 12
    #BWOORbBObX6NKVM4zcuOEr6WfYoDxbxpD#Dt#xO9#K9X#b2jHG1db = 13
    X5l1iaK2NsfyUQHKw4hQtJfxzUf6v#6WNYuIniTr12P6US@#JhBddb = 14
    rAs2GexbfAb1SqMnczDgq@D6Bah132VWUx#MJrDMh#Nb0lP2#U2Z1X = 15
]]]

// map from call signs to indexes
STRINGMAP = [[[|
    =
    Tangmere=1
    Kenley=2
    Northolt=3
    Debden=4
    NorthWeald=5
    Hornchurch=6
    BigginHill=7
]]]

// answer key
CP_ANSWERS = [[[|
    =
    Tangmere0=w1r2w5|Kenley0=r1r3b1|Northolt0=b1w5b6|Debden0=w1b5r8|NorthWeald0=r1w3b8|Hornchurch0=b1r7w9|BigginHill0=w4b2w1
    Tangmere1=w3r1r4|Kenley1=b2r6b9|Northolt1=r4r5w1|Debden1=b4r1r9|NorthWeald1=r4w6w2|Hornchurch1=w1w5b4|BigginHill1=w3b6w5
    Tangmere2=b4b1w7|Kenley2=r4w4w3|Northolt2=r3w7w6|Debden2=w3b1r2|NorthWeald2=r3r4b7|Hornchurch2=r4r1r1|BigginHill2=w6r3w8
    Tangmere3=b2r7w1|Kenley3=w1r1r2|Northolt3=b4b3r7|Debden3=w1r6w4|NorthWeald3=b1b4r5|Hornchurch3=r2w4b6|BigginHill3=b3b7w9
    Tangmere4=r3w4r1|Kenley4=b2b4b1|Northolt4=w3w4b7|Debden4=b2r4r3|NorthWeald4=r2b3w7|Hornchurch4=r4r5w4|BigginHill4=w2r5r4
    Tangmere5=w2r5w8|Kenley5=w1b5b3|Northolt5=r2w7r3|Debden5=w3w3r5|NorthWeald5=w4b2w8|Hornchurch5=b2b5b1|BigginHill5=w3r3r1
    Tangmere6=r4b5r8|Kenley6=w4w3w2|Northolt6=b3r7r1|Debden6=w2r1b3|NorthWeald6=w3r6r8|Hornchurch6=r3w5w2|BigginHill6=r2b2r9
    Tangmere7=b3b7b4|Kenley7=r1b6w5|Northolt7=r4r6b5|Debden7=b4b6w7|NorthWeald7=w2r2w7|Hornchurch7=w1w2w6|BigginHill7=b1w1r8
    Tangmere8=w4w4w5|Kenley8=r2b1w1|Northolt8=b1b7b4|Debden8=b1w4r2|NorthWeald8=r4w7b6|Hornchurch8=b4b3r5|BigginHill8=b4w7b9
    Tangmere9=w3w6w2|Kenley9=r1w4w9|Northolt9=b2b6w7|Debden9=r3b5r4|NorthWeald9=w1r3b5|Hornchurch9=r1r2b8|BigginHill9=w2r7b8
    Tangmere10=b1w7r2|Kenley10=r3r5r7|Northolt10=w3w2r7|Debden10=b2w2w5|NorthWeald10=b4b3b9|Hornchurch10=b1b1b5|BigginHill10=r1w4b7
    Tangmere11=r3w2w9|Kenley11=r4b7w5|Northolt11=w4r2w6|Debden11=b4r7r2|NorthWeald11=b2w6w4|Hornchurch11=b2r6w1|BigginHill11=b3r2b1
    Tangmere12=b2w2b3|Kenley12=b3b1b8|Northolt12=b2r3w5|Debden12=w1r1b3|NorthWeald12=r1r6w2|Hornchurch12=r1w3w2|BigginHill12=b2r4w8
    Tangmere13=r4r2r2|Kenley13=b4w6w1|Northolt13=b3w3w2|Debden13=w4r4w7|NorthWeald13=w3w1w7|Hornchurch13=r2b1w6|BigginHill13=b4b5w7
    Tangmere14=w3r5r9|Kenley14=w3r6w9|Northolt14=r2r5b7|Debden14=b1b2w3|NorthWeald14=r2w7w6|Hornchurch14=w4r4w1|BigginHill14=w3w4w2
]]]

$(include font-finest.inc)

script[cp]:
    condition = is_game()
    code = [[[$(CRLF)
        cpactive = "";
        last_shield = "";
        last_call = "";

        // EGA needs the half-width transform to filter out dither patterns
        transform = ("$(CPID)" == "EGA") ? SF_HALFWIDTH : 0;

        func update()
        {
            // activate the protection?
            match = (scraper_string("$(ID_STRING_RGN)", "finest", $(ID_STRING_COLOR), transform) == "FrequencyCipher");
            if (match)
            {
                // get the shield image
                shield = scraper_match("$(SHIELD_MATCH_RGN)", "$(SHIELD_MATCH_FP)", MF_MOUSE);

                // get the call sign
                callstr = scraper_string("$(CALL_STRING_RGN)", "finest", $(CALL_STRING_COLOR), transform);
                callid = strmap(callstr, "$(STRINGMAP)");
                if (shield != last_shield && callstr != last_call)
                {
                    echo("Shield: " + scraper_fingerprint("$(SHIELD_MATCH_RGN)") + " = " + shield);
                    echo("Call: " + callstr + " = " + callid);
                    last_shield = shield;
                    last_call = callstr;
                }

                if (shield && callid)
                {
                    // compute value by spinning the wheel
                    index = (int(shield) - 1 + 2 * int(callid)) % 15;
                    value = strmap(callstr + str(index), "$(CP_ANSWERS)");

                    // compute the string
                    prefix = "!!lec\\finest";
                    suffix = ".png!!";
                    text = prefix + substr(value, 0, 2) + suffix + "   " +
                           prefix + substr(value, 2, 2) + suffix + "   " +
                           prefix + substr(value, 4, 2) + suffix;

                    // if matches existing value, ignore
                    if (value != cpactive)
                    {
                        echo("Activating copy protection: shield " + shield + " string " + string + " locid " + locid);
                        cpactive = value;

                        // launch the script now that we know the result
                        if (!prop("noautocp"))
                            cpscript = script_run_async("cpauto", value);

                        // show the overlay image
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", 1, "The frequency is:   " + text);
                    }
                }
            }

            // deactivate the protection?
            if (cpactive != "" && !script_running(cpscript) && !match)
            {
                overlay_hide("cpoverlay");
                cpactive = "";
                echo("Deactivating copy protection");
            }
        }

        func cpauto(value)
        {
            input_lockout(true);

            // do a big relative move to the bottom left to get to a known position
            mouse_move_rel(-127, 127);
            sleep(1000);
            lastx = lasty = 0;
            curnums = scraper_string("$(TUNE_STRING_RGN)", "finest", $(TUNE_STRING_COLOR), transform);
            echo("curnums = " + curnums);
            echo("curnum = " + substr(curnums, 0, 1) + " " + substr(curnums, 4, 1) + " " + substr(curnums, 8, 1));

            // X positions: color0 = 16, num0 = 40, color1 = 64, num1 = 90, color2 = 116, num3 = 142
            // Y positions: pink/down = -56, white = -76, blue/up = -96

            // first color
            color = substr(value, 0, 1);
            if (color == "r") { mouse_move_rel(16 - lastx, -56 - lasty); lastx = 16; lasty = -56; mouse_click(0); sleep(500); }
            if (color == "b") { mouse_move_rel(16 - lastx, -96 - lasty); lastx = 16; lasty = -96; mouse_click(0); sleep(500); }

            // first number
            number = int(substr(value, 1, 1));
            delta = (10 + number - substr(curnums, 0, 1)) % 10;
            if (delta >= 1 && delta <= 5)
            {
                mouse_move_rel(40 - lastx, -96 - lasty); lastx = 40; lasty = -96;
                if (delta >= 1) { mouse_click(0); sleep(100); }
                if (delta >= 2) { mouse_click(0); sleep(100); }
                if (delta >= 3) { mouse_click(0); sleep(100); }
                if (delta >= 4) { mouse_click(0); sleep(100); }
                if (delta >= 5) { mouse_click(0); sleep(100); }
            }
            if (delta > 5)
            {
                mouse_move_rel(40 - lastx, -56 - lasty); lastx = 40; lasty = -56;
                if (delta <= 9) { mouse_click(0); sleep(100); }
                if (delta <= 8) { mouse_click(0); sleep(100); }
                if (delta <= 7) { mouse_click(0); sleep(100); }
                if (delta <= 6) { mouse_click(0); sleep(100); }
            }

            // second color
            color = substr(value, 2, 1);
            if (color == "r") { mouse_move_rel(64 - lastx, -56 - lasty); lastx = 64; lasty = -56; mouse_click(0); sleep(500); }
            if (color == "b") { mouse_move_rel(64 - lastx, -96 - lasty); lastx = 64; lasty = -96; mouse_click(0); sleep(500); }

            // second number
            number = int(substr(value, 3, 1));
            delta = (10 + number - substr(curnums, 4, 1)) % 10;
            if (delta >= 1 && delta <= 5)
            {
                mouse_move_rel(90 - lastx, -96 - lasty); lastx = 90; lasty = -96;
                if (delta >= 1) { mouse_click(0); sleep(100); }
                if (delta >= 2) { mouse_click(0); sleep(100); }
                if (delta >= 3) { mouse_click(0); sleep(100); }
                if (delta >= 4) { mouse_click(0); sleep(100); }
                if (delta >= 5) { mouse_click(0); sleep(100); }
            }
            if (delta > 5)
            {
                mouse_move_rel(90 - lastx, -56 - lasty); lastx = 90; lasty = -56;
                if (delta <= 9) { mouse_click(0); sleep(100); }
                if (delta <= 8) { mouse_click(0); sleep(100); }
                if (delta <= 7) { mouse_click(0); sleep(100); }
                if (delta <= 6) { mouse_click(0); sleep(100); }
            }

            // third color
            color = substr(value, 4, 1);
            if (color == "r") { mouse_move_rel(116 - lastx, -56 - lasty); lastx = 116; lasty = -56; mouse_click(0); sleep(500); }
            if (color == "b") { mouse_move_rel(116 - lastx, -96 - lasty); lastx = 116; lasty = -96; mouse_click(0); sleep(500); }

            // third number
            number = int(substr(value, 5, 1));
            delta = (10 + number - substr(curnums, 8, 1)) % 10;
            if (delta >= 1 && delta <= 5)
            {
                mouse_move_rel(142 - lastx, -96 - lasty); lastx = 142; lasty = -96;
                if (delta >= 1) { mouse_click(0); sleep(100); }
                if (delta >= 2) { mouse_click(0); sleep(100); }
                if (delta >= 3) { mouse_click(0); sleep(100); }
                if (delta >= 4) { mouse_click(0); sleep(100); }
                if (delta >= 5) { mouse_click(0); sleep(100); }
            }
            if (delta > 5)
            {
                mouse_move_rel(142 - lastx, -56 - lasty); lastx = 142; lasty = -56;
                if (delta <= 9) { mouse_click(0); sleep(100); }
                if (delta <= 8) { mouse_click(0); sleep(100); }
                if (delta <= 7) { mouse_click(0); sleep(100); }
                if (delta <= 6) { mouse_click(0); sleep(100); }
            }

            // final click
            mouse_move_rel(76 - lastx, -32 - lasty); mouse_click(0); sleep(1000);
            input_lockout(false);
        }
    ]]]
end
