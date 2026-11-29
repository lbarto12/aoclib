#include <aoclib/lib.h>

using namespace aoc;

int main() {
    str text = "id=12, name=345 | id=6, name=78 | id=901, name=2";

    regex re(R"(id=(\d+), name=(\d+))");

    vec<vec<str>> groups = re.findgroups(text);

    println(groups);

    for (const vec<str>& match : groups) {
        println("id:", match[0], "name:", match[1]);
    }
}
