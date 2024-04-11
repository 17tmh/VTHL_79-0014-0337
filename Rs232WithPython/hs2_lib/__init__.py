# Warning:
# This structure give me a "double import warning" when running the modules with
# py -m hs2_lib.hs2_objdir com5
# py -m hs2_lib.common
# Haven't figured this out yet!
# https://stackoverflow.com/questions/43393764/python-3-6-project-structure-leads-to-runtimewarning

from .hs2_objdir import ObjDir_ReadByte, ObjDir_ReadWord, ObjDir_WriteByte
from .common import port_helptext
