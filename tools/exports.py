"""Read and write the export files of the SDK (exports/<release>/<arch>.exports).

An export file holds one block for each library:

    library /usr/lib/libSystem.B.dylib
    current-version 88.0.0
    compatibility-version 1.0.0
    twolevel yes
    sub-library libmathCommon
    reexport /usr/lib/system/libmathCommon.A.dylib
    T _printf
    D _environ
    end

The symbol kinds are T (code), D (data), A (absolute) and W (weak
definition). Lines that start with "#" are comments.
"""


class Library:
    """Hold the interface of one library for one architecture."""

    def __init__(self, install_name):
        """Make an empty record for the library with INSTALL_NAME."""
        self.install_name = install_name
        self.current_version = "1.0.0"
        self.compat_version = "1.0.0"
        self.twolevel = True
        self.umbrella = None
        self.sub_umbrellas = []
        self.sub_libraries = []
        self.clients = []
        self.reexports = []          # re-exported through umbrella commands
        self.reexport_commands = []  # re-exported with LC_REEXPORT_DYLIB
        self.symbols = {}            # name -> kind
        self.note = None


def read(path):
    """Read the export file at PATH and return a dict: install name -> Library."""
    libs = {}
    lib = None
    with open(path) as f:
        for line in f:
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            key, _, value = line.partition(" ")
            if key == "library":
                lib = Library(value)
                libs[value] = lib
            elif key == "end":
                lib = None
            elif key in ("T", "D", "A", "W"):
                lib.symbols[value] = key
            elif key == "current-version":
                lib.current_version = value
            elif key == "compatibility-version":
                lib.compat_version = value
            elif key == "twolevel":
                lib.twolevel = value == "yes"
            elif key == "umbrella":
                lib.umbrella = value
            elif key == "sub-umbrella":
                lib.sub_umbrellas.append(value)
            elif key == "sub-library":
                lib.sub_libraries.append(value)
            elif key == "client":
                lib.clients.append(value)
            elif key == "reexport":
                lib.reexports.append(value)
            elif key == "reexport-command":
                lib.reexport_commands.append(value)
            elif key == "note":
                lib.note = value
            else:
                raise ValueError("%s: unknown line: %s" % (path, line))
    return libs


def write(path, libs, header=None):
    """Write the libraries in the dict LIBS to the export file at PATH.

    HEADER is an optional list of comment lines for the top of the file.
    """
    with open(path, "w") as out:
        for h in header or []:
            out.write("# %s\n" % h)
        for name in sorted(libs):
            lib = libs[name]
            out.write("library %s\n" % lib.install_name)
            if lib.note:
                out.write("note %s\n" % lib.note)
            out.write("current-version %s\n" % lib.current_version)
            out.write("compatibility-version %s\n" % lib.compat_version)
            out.write("twolevel %s\n" % ("yes" if lib.twolevel else "no"))
            if lib.umbrella:
                out.write("umbrella %s\n" % lib.umbrella)
            for n in lib.sub_umbrellas:
                out.write("sub-umbrella %s\n" % n)
            for n in lib.sub_libraries:
                out.write("sub-library %s\n" % n)
            for n in lib.clients:
                out.write("client %s\n" % n)
            for n in lib.reexports:
                out.write("reexport %s\n" % n)
            for n in lib.reexport_commands:
                out.write("reexport-command %s\n" % n)
            for s in sorted(lib.symbols):
                out.write("%s %s\n" % (lib.symbols[s], s))
            out.write("end\n")
