#!/bin/sh
# inpconv.sh : convert an input file to the form of DNAg5-1.0.2,
# DNAg5R-1.0.3 and DNAg3C-1.0.2 (class Epsparams and class
# dsPackparams with the names of the program).
#   sh inpconv.sh old.inp > new.inp
# It reads the older forms
#   class Cparams                      (DNAg5-1.0.0, DNAg5R-1.0.1,
#                                       DNAg3C-1.0.0, ...)
#   class Epsparams, class dsPackparams (DNAg5-1.0.1, DNAg5R-1.0.2,
#                                       DNAg3C-1.0.1)
# and renames the items:
#   epsForZeroDiv -> zero          epsForNghd -> dphi_nghd
#   dphic         -> dphi_restrt   roundoff   -> s_roundoff
#   imzero        -> Imphi_zero
# ds, ratioSub, dsSubMin, gapDetour, ratioDetour, dsDetourMax,
# dsHeightMin and nSubDetour go to dsPackparams with the same names.
# epsBasic, epsForEq, mixingrate, dsjrate, dsrate, dsrateFdphimin,
# dphirmin and dphiimin are no longer used and are dropped.
# The other classes are copied as they are.
tr -d '\r' < "$1" | awk '
function put(grp, type, name, value) {
    line = sprintf("    %-8s %-13s = %s", type, name, value)
    if (grp == "E") E[++ne] = line
    else            D[++nd] = line
}
function flush() {
    print "class Epsparams : public jparams {"
    for (i = 1; i <= ne; i ++) print E[i]
    print "    bool     Debug = OFF;"
    print "};"
    print "class dsPackparams : public jparams {"
    for (i = 1; i <= nd; i ++) print D[i]
    print "    bool     Debug = OFF;"
    print "};"
    done = 1
}
BEGIN {
    new["epsForZeroDiv"] = "E zero";       new["zero"]        = "E zero"
    new["epsForNghd"]    = "E dphi_nghd";  new["dphi_nghd"]   = "E dphi_nghd"
    new["dphic"]         = "E dphi_restrt";new["dphi_restrt"] = "E dphi_restrt"
    new["roundoff"]      = "E s_roundoff"; new["s_roundoff"]  = "E s_roundoff"
    new["imzero"]        = "E Imphi_zero"; new["Imphi_zero"]  = "E Imphi_zero"
    new["ds"]          = "D ds";          new["ratioSub"]    = "D ratioSub"
    new["dsSubMin"]    = "D dsSubMin";    new["gapDetour"]   = "D gapDetour"
    new["ratioDetour"] = "D ratioDetour"; new["dsDetourMax"] = "D dsDetourMax"
    new["dsHeightMin"] = "D dsHeightMin"; new["nSubDetour"]  = "D nSubDetour"
    ne = 0; nd = 0; inblk = 0; done = 0; pending = 0
}
/^class (Cparams|Epsparams|dsPackparams)([ :{]|$)/ { inblk = 1; pending = 1; next }
inblk && /^};/ { inblk = 0; next }
inblk {
    type = $1
    name = $2; sub(/=.*/, "", name)
    value = $0; sub(/^[^=]*= */, "", value)
    if (name == "Debug") next
    if (name in new) {
        split(new[name], a, " ")
        put(a[1], type, a[2], value)
    }
    next
}
{
    if (pending && !done) flush()
    print
}
END { if (pending && !done) flush() }'
