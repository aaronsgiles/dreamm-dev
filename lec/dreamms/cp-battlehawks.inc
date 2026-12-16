//
// copy protection script for Battlehawks
//

// recognize the "Recognition Test" string
STRING_RGN = BFmS4naVc
STRING_COLOR = 0 // background color

// regions and fingerprints for the plane images
PLANE_MATCH_RGN = BoaVc5Nrh
PLANE_MATCH_FP = [[[,
    // CGA versions
    Mm79Of9DmMP0slgg4@if0A@0NYMln6cXbYaNabSPR@yqiTP4b2@1ZS = 45
    Mm79Ofbx7mH0SWUrA9kSqon29CZKr5R6B6yNyOfoF@KjCYX4oYKRFS = 47
    X70SGfjHhRr0ykuo09iitrD0jun#n5z@Kv6N4z0mR@wwm2z4o20YRS = 49
    Mm79Of9DmMP0yplhA9@Nhz70@hTgX6K1WSGN0peFV@l5fkv4b2@1ZS = 51
    Mm79Ofbpfez0ykuo098#bKj2PxzmH6SLKtOP4z0mR@MAslv4b2@1ZS = 53
    FOpi6f9DmMP0ykuo09mK26r0AzYnf60zrWaN4z0mR@0XidX4ll#sdS = 55
    Mm79Of9DmMP0ykuo09WMXlr0fY3Pv63HUfqN4z0mR@0XidX4b2@1ZS = 57
    Mm79Of9DmMP0ykuo09GCzyH28yzXz6IY7SaN4z0mR@0XidX4b2@1ZS = 59
    Mm79Of9DmMP0ykuo09CUj5b0I9Bg76peXsSN4z0mR@0XidX4b2@1ZS = 61
    CYEImf9DmMP0ykuo09CNIIL0YTz4j6pYxveN4z0mR@0XidX4gu#tBS = 63
    Mm79OfNqSDz0ykuo09MXfB71Ypx@n5ztz@iN4z0mR@8FSRj4b2@1ZS = 65
    Mm79Of9DmMP0nR2iA9EKM#X0S3y976nO@diNOv0qZ@0XidX4b2@1ZS = 67
    CcvW6fT#Z7H0ykuo095MiZj0lC18L5OhqION4z0mR@nlOnD4fbvGZS = 69
    Mm79Ofq46Pf1ykuo09CVewT1IZEdX5hTlGmNbgRtF@xRtuT5b2@1ZS = 71
    Mm79Of4z68r0x0A9A8Kzw6T0vjAV@6gR1RyNUNj29@NdxL74b2@1ZS = 73

    // 16-color versions
    hToNGVQ218H#lIS0E7k7WzH#ZzTAr#NM5oqHUSLBZ1PsxIPy2DsFRY = 45
    hToNGVJVClX#Kmtaw3qbKoXyEd0wf571bR#Hbl6nd1G8xbnyI8dWpY = 47
    YSGxCVUumxb#fR9Y83veDKv#QPSGz5eKZfyHVGnWZ1M@G1PySs7cpY = 49
    hToNGVQ218H#2136U3FWlT3#bYYc@#92EReH7gwzl18E95Ly2DsFRY = 51
    hToNGV3NBZv#fR9Y83DdrtXyqba8j#317OmDVGnWZ1alWEPy2DsFRY = 53
    xMNBSVQ218H#fR9Y83yWuqP#fw@N3#A9S8WHVGnWZ1ZixtfymzSLNY = 55
    hToNGVQ218H#fR9Y83T0NZL#ZDwtz#4mfF#HVGnWZ1Zixtfy2DsFRY = 57
    hToNGVQ218H#fR9Y83186y7yp3a@L#nGeBWHVGnWZ1Zixtfy2DsFRY = 59
    hToNGVQ218H#fR9Y83MKvy@#smcxH#4ztYCHVGnWZ1Zixtfy2DsFRY = 61
    zgVu6VQ218H#fR9Y83S2x7X#Mdq07#IbDoWHVGnWZ1ZixtfybNKIpY = 63
    hToNGVjiItj#fR9Y83EhvIr9HG@H7xx1sFaHVGnWZ1iocpLy2DsFRY = 65
    hToNGVQ218H#hOVHg3D#xtf#XJHDj#qYH8OH9VjER1Zixtfy2DsFRY = 67
    x839#VWJQEz#fR9Y83LKYpf#yMbrnx4jukiHVGnWZ1t1EjjyEDn@VY = 69
    hToNGVFXm@H9fR9Y83oIN8L9aWRMzxWLzhyHCFMN11afpEjx2DsFRY = 71
    hToNGVemQtr#XDrHI0UVzgH#ADs3X#ZDnQyHSzah91zCQNXy2DsFRY = 73
]]]

// answer key
CPANSWERS = [[[|
    =
    45=yamamoto
    47=carrier
    49=infamy
    51=rabaul
    53=hellcat
    55=spruance
    57=cruiser
    59=fletcher
    61=flattop
    63=cactus
    65=midway
    67=catalina
    69=corsair
    71=sendai
    73=halsey
]]]

$(include font-battlehawks.inc)

script[cp]:
    condition = is_game()
    code = [[[$(CRLF)
        cpactive = "";
        last_plane = "";

        func update()
        {
            // activate the protection?
            match = (scraper_string("$(STRING_RGN)", "battlehawks", $(STRING_COLOR), SF_BGCOLOR) == "RecognitionTest");
            if (match)
            {
                // extract the plane id
                plane = scraper_match("$(PLANE_MATCH_RGN)", "$(PLANE_MATCH_FP)");

                // if we got legit values, go into the active state
                if (plane)
                {
                    if (plane != lastplane)
                    {
                        echo("Plane = " + scraper_fingerprint("$(PLANE_MATCH_RGN)") + " - plane = " + plane);
                        lastplane = plane;
                    }

                    // look up the answer
                    value = strmap(plane, "$(CPANSWERS)");

                    // if matches existing value, ignore
                    if (value != cpactive)
                    {
                        echo("Activating copy protection: plane ", plane);
                        cpactive = value;

                        // launch the script now that we have set the code values
                        if (!prop("noautocp"))
                            cpscript = script_run_async("cpauto", value);

                        // show the overlay image
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", 1, "The password is: " + value);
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
