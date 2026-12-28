// Launcher categories: which options each settings page lists, and under which heading.
//
// Options are looked up by their settings.ini key, so the same table serves Resistance 2 and Resistance 3:
// a key the port does not have is skipped, and a group with none of its keys is left out. "prefix*" matches
// every key that starts with prefix. The section an option was registered with (add_option) is unchanged
// and still decides what Auto-detect resets; only where it is shown comes from here. An option no visible group
// lists (P_HIDDEN groups: testing, diagnostics, experimental) is not shown: cat_mark_hidden() marks it hidden, so it
// keeps its default (see Setting::hidden).
#define P_HIDDEN (-1)
struct CatGroup { int page; const char* head; const char* keys; };
static const CatGroup g_cat[] = {
    { P_DISPLAY,  "SCREEN",                        "display window monitor winremember resizable altenter minpause altmenu accesskeys aspect hudfix gamma brighten" },
    { P_DISPLAY,  "FRAME RATE",                    "fps vsync menufps present dsync refreshswitch" },
    { P_DISPLAY,  "HDR",                           "hdr hdr_paper hdr_peak hdr_sat" },
    { P_GRAPHICS, "RESOLUTION",                    "res dynres dynresfloor filter" },
    { P_GRAPHICS, "QUALITY",                       "aniso lodbias shadowscale fxfullres ssao aoquality waterssr shadowpcf fullres lodscale noloadshed" },
    { P_GRAPHICS, "VIEW",                          "fov" },
    { P_GRAPHICS, "EFFECTS AND ACCESSIBILITY",     "fx_* colorblind" },
    { P_GRAPHICS, "PC REMASTER (OFF = PS3 LOOK)",  "mblur untint lut lutmix texhd decals" },
    { P_UPSCALE,  "ANTI-ALIASING AND UPSCALING",   "fsr upscale dlsspreset sharpen objmv fsr_fxreactive" },
    { P_UPSCALE,  "FRAME GENERATION AND LATENCY",  "dlss_fg fg_backend reflex latency" },
    { P_PERF,     "PROCESSOR",                     "cpu" },
    { P_PERF,     "SHADER CACHE",                  "shaders precompile shaderthreads shaderinterp" },
    { P_CONTROLS, "AIMING AND STICKS",             "msensy adssens aimtoggle aimassist deadzone curve outerdz antidz trigdz turnboost modernaim moderncurve moderndz crouchmode sprintmode reticle hitmarker crosshair xhair_color xhair_size" },
    { P_CONTROLS, "CONTROLLER",                    "padbackend padglyphs nswap enterbtn rumble p1pad lightbar pad_disconnect_pause pad_southpaw" },
    { P_CONTROLS, "GYRO",                          "gyro gyrosens gyroinvy gyrospace gyrocal" },
    { P_CONTROLS, "LOCAL CO-OP",                   "coop p2pad p2kb" },
    { P_CONTROLS, "PC REMASTER (OFF = PS3 LOOK)",  "sixaxis adtrig wkeys" },
    { P_CONTROLS, "CONTROLLER BUTTONS",            "padmap_*" },
    { P_AUDIO,    "SOUND",                         "volume audio_mono speakers audio_channels audio_buffer" },
    { P_AUDIO,    "IN THE BACKGROUND",             "background padbg" },
    { P_AUDIO,    "PC REMASTER (OFF = PS3 LOOK)",  "spatial fullrange hfcut" },
    { P_UI,       "NOTIFICATIONS",                 "trophytoast trophystyle" },
    { P_UI,       "MOVIES",                        "cutscene_skip cutscene_skip_all skiphint" },
    { P_UI,       "OVERLAYS",                      "overlay ovgraph uiscale benchkey" },
    { P_UI,       "PHOTO MODE AND DISCORD",        "photo freecam discord" },
    { P_ADVANCED, "START-UP",                      "skipintro language" },
    { P_ADVANCED, "CUSTOM DIFFICULTY",             "diff_dmg diff_health diff_ammo" },
    { P_ADVANCED, "CHEATS (SINGLE PLAYER)",        "cheat_god cheat_ammo cheat_grenades cheat_keys unlock_all" },
    { P_ADVANCED, "MODS AND TEXTURES",             "mods texpack hdui" },
    { P_ADVANCED, "SAVES",                         "savedir savebackup" },
    { P_ADVANCED, "CPU THREADS",                   "pcores threadprio" },
    { P_ADVANCED, "UPDATES",                       "updates" },
    { P_HIDDEN,   "TESTING (NEW FIXES)",           "t_acc_buffers t_acc_strict t_acc_shaderprec t_acc_commitflush t_acc_adslate t_acc_avneighbour t_acc_avlazy t_zcull_mode t_zcull_exactfast t_ovlget_fast t_skinid t_skinedge t_sidpreload t_pipenorm t_pipesave t_shaderrecord t_pipedyn t_piperecent t_pipecold t_pipecoldbudget t_vpprecise t_skinfar t_msaa t_eqfar t_flickerab t_fxsmap t_fxsmapsurf t_animguard t_j403pop t_zcullapprox t_zcullcount t_levelescape t_dofself t_dofdepth t_dofps3fix t_dofrecover t_dofgpukeep t_dofexactmt t_dofps3gate t_dofps3guards t_texexpiry t_reintcheck t_mtseed t_pgs t_lsclear t_binkmc t_cull t_jobfill t_lrspin t_lrspinsite t_spureqfast t_spurskspin t_spursbackoff t_jobhelp t_njcheck t_ftexclude t_scalemin t_scalematch t_scenefit t_surftrim t_helperthreads t_reflex_auto t_occ_precise_hot t_zcull_find t_zcull_retire t_pushdesc t_flarehold t_flaresmooth t_flareavg t_query_fresh t_semfixseed t_inheritcycle t_evqdestroy t_locksleep t_sigpoll t_lwmutex t_levelpoll t_mmfast t_avmmexact t_fifochain t_sameskip t_fifodirect2 t_labelkick t_framelabelfast t_icallcache t_icall2way t_texrtreuse t_texhashfast t_rebarrings t_aahookfast t_quiet_timers t_rsxmt t_pushdelta t_split2steal t_nullfs t_fenvmemo t_zcullrecycle t_eqcutout t_eqcutloose t_eqnearowned t_fiforelink t_fxsmapall t_a2csoft t_zcull20198 t_depthdma20181 t_fpflowctrl20173 t_texun3d t_mtdrainidle t_offloadspin t_objmv_cache t_rtrcmpexact t_fgscenehold t_fgcutreset t_fgdoorcond t_fgholdhist t_fgdeformwarm t_objmv_skin_xform t_objmv_nearest_pair t_objmv_vs_reset t_fg_base_gate t_fg_mvdilate t_flareratio t_eqmsaa t_eqmsaa_samplez t_skinidmsaa t_fmadds_fused t_fmas_exact t_farith_exact t_vmx_nj t_vexplog t_spu_xfloat t_waitflush t_texpool_lock t_subopt_keep t_lazyrb t_spu_fpmode t_spu_dpnear t_occnowait t_occnowaitslow t_padsteam t_tex_slot_memo t_pipe_memo_big t_occ_aa_samples t_lod_exact t_fg_recreate_off t_fg_lowbase_notice t_fg_vsync_recheck t_pacing_tol t_audio_limit_smooth t_spufast t_rsxwake t_spu_dpdenorm t_occwaitkick t_cardt t_physdt t_cs_prewarm t_pass_prewarm t_query_inpass t_voteoffload t_mainprio t_keepawake t_cond_batch t_texflicker t_mem_priority t_hkfast t_zcullhint t_fpancache t_eqskinmemo t_aavpmemo t_laneprio t_lanesteal t_lrspinalways t_vecstorecoh t_hostlabels" },
    { P_HIDDEN,   "TESTING (DIAGNOSTIC LOGS)",     "t_frametime t_hitchlog t_fgdiag t_probediag t_animlog t_j403log t_njstats t_waitstat t_vramlog t_gpupass t_vrambudget t_levelend t_perf_diag t_lbubdiag" },
    { P_HIDDEN,   "DIAGNOSTICS",                   "fifodiff texdump" },
    { P_HIDDEN,   "EXPERIMENTAL",                  "native_r" },
};
static const char* g_page_title[P_COUNT] = { "Display", "Graphics", "Upscaling & Frame Generation", "Performance",
                                             "Controls", "Audio", "Interface & Notifications", "Advanced",
                                             "Trophies", "Saves & tools", "About", "Home" };
static const char* g_page_intro[P_COUNT] = {
    "How the game window looks and how fast it runs.",
    "Image quality. Higher settings look better and cost more GPU time.",
    "Anti-aliasing, DLSS / FSR / XeSS upscaling, sharpening and frame generation.",
    "How the game uses your processor and builds its shaders.",
    "",
    "Sound output, and what the game does while it is in the background.",
    "Notifications, hints and overlays the game shows while you play.",
    "Start-up, mods, saves and updates.",
    "", "", "", "" };

// calls f(index into g_set) for every option the space-separated key list names, in list order
template <class F> static void cat_each(const char* keys, F f)
{
    for (const char* p = keys; *p;) {
        while (*p == ' ') p++;
        const char* e = p; while (*e && *e != ' ') e++;
        if (e > p) {
            const bool pre = e[-1] == '*';
            const size_t n = (size_t)(e - p) - (pre ? 1 : 0);
            for (size_t i = 0; i < g_set.size(); i++) {
                const char* k = g_set[i].key;
                if (pre ? strncmp(k, p, n) == 0 : (strlen(k) == n && strncmp(k, p, n) == 0)) {
                    f((int)i);
                    if (!pre) break;
                }
            }
        }
        p = e;
    }
}
static void cat_group(float x, float& y, float w, const char* head, const std::vector<int>& rows, bool& first)
{
    if (rows.empty()) return;
    if (!first) y += SF(18);
    first = false;
    deco(D_H2, RectF(x, y, w, SF(22)), head); y += SF(26);
    for (int si : rows) layout_setting_row(x, y, w, si);
}
// the groups of one page
static void layout_cat_groups(float x, float& y, float w, int page, bool first = true)
{
    for (auto& g : g_cat) {
        if (g.page != page) continue;
        std::vector<int> rows;
        cat_each(g.keys, [&](int i) { rows.push_back(i); });
        if (page == P_GRAPHICS && !strncmp(g.head, "PC REMASTER", 11)) {
            // the handheld preset is a button, so this group is shown even when no remaster row exists
            if (rows.empty()) { if (!first) y += SF(18); first = false; deco(D_H2, RectF(x, y, w, SF(22)), g.head); y += SF(26); }
            else cat_group(x, y, w, g.head, rows, first);
            layout_remaster_graphics_buttons(x, y, w);
            continue;
        }
        cat_group(x, y, w, g.head, rows, first);
    }

}

// Setting::hidden for every option no visible group lists. Called once, after every option is registered.
static void cat_mark_hidden()
{
    for (auto& s : g_set) s.hidden = true;
    for (auto& g : g_cat)
        if (g.page != P_HIDDEN) cat_each(g.keys, [&](int i) { g_set[i].hidden = false; });
    cat_each(LX_TOOLS_KEYS, [&](int i) { g_set[i].hidden = false; });     // rows on the Saves & tools page
}
