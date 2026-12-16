//
// copy protection script for Masterblazer
//

// question region
STRING_RGN = CAAQU@@S4AATh@@WF
STRING_COLOR = 15

// answer key
CPANSWERS = [[[|
    =
     P2L6=kickstart disk now when the workbench is
     P4L2=the one with the most points wins it's easy to play difficult to master but go
     P4L6=powerful droids for the upper screen section player 1 joystick 1
     P5L3=around in 90 degrees steps rotosnap to face the opponent's goal when the ball
     P5L4=is captured it changes to your colour and there is an audible warning
     P5L7=blast the ball press the fire button the plasmorb must be in your energy field
     P6L3=the barriers to damage his rotofoil you have to drive a crazy zig-zag course
     P6L5=choose the opponent another player or a computer controlled droid select
     P7L1=some hints for control and tactics of the rotofoil and its functions of the first earth-ling ever
     P7L5=that your rotofoil is surrounded by a big pillow of energy that's your bumpfield and
     P8L4=and you'll automatically rotosnap to face the goal don't blast the instant you capture the
     P8L6=moving in the same direction the ball was blasted in
     P8L7=watch your screen when the plasmorb is aimed between the goalbeams blast if
     P9L2=even the best blazer doesn't have the ball all the time when you don't you're on defense
     P9L4=if you're chasing your opponent downgrid don't get directly behind him jam in from
     P9L7=louder the buzz the better the blast
    P10L3=round with an earthling
    P10L5=ballblazer 3097 i'm slan sterling the voice of the void and ethercasting
    P10L6=with me today is arboster kipling one of the greatest masterblazers of
    P11L2=saw action in space praise mind the great madness is behind us and what we
    P11L5=nervous system of any creature in the galaxy
    P11L8=modesty aside arboster
    P12L3=go in the universe there's only one regulation ballblazer game three minutes two
    P12L8=all these boys are hearing now is that freeball rhythm driving driving
    P13L3=pushfield yet
    P14L2=xarta is out ahead
    P14L5=dary and back into the grid he maneuvers around the earthling captures
    P14L6=the ball directly in front of the goal
    P15L2=long silence
    P15L9=per second the terran rushes and
]]]

$(include font-master.inc)

script[cp]:
    condition = is_game()
    code = [[[$(CRLF)
        cpactive = "";

        func update()
        {
            // activate the protection?
            str = scraper_string("$(STRING_RGN)", "master", $(STRING_COLOR));
            match = (substr(str, 0, 13) == "PLEASECONSULT");
            if (match)
            {
                // get the string with the positions
                page = int(substr(str, strstr(str, "PAGE") + 4, 2));
                line = int(substr(str, strstr(str, "LINE") + 4, 2));
                word = int(substr(str, strrstr(str, "WORD") + 4, 2));

                // if we got legit values, go into the active state
                if (page && line && word)
                {
                    // get final values
                    text = strmap("P" + page + "L" + line, "$(CPANSWERS)");
                    value = strword(word - 1, text);

                    // if matches existing value, ignore
                    if (value != cpactive)
                    {
                        echo("Activating copy protection: page ", page, " line ", line, " word ", word);
                        cpactive = value;

                        // launch the script now that we have set the code values
                        if (!prop("noautocp"))
                            cpscript = script_run_async("cpauto", value);

                        // show the overlay image
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", 1,  "The answer is:   " + value);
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
            sleep(1000);
            keyboard_type(value + "\r");
            input_lockout(false);
        }
    ]]]
end
