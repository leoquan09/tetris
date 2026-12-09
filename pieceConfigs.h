#ifndef PIECECONFIGS_H
#define PIECECONFIGS_H

#include <array>

namespace piece_configs {
    class t_piece
    {
    public:
        int rotation = 0;
        std::array<std::array<std::array<int, 3>, 3>, 4> positions {{
            {{
                {{0, 1, 0}},
                {{1, 1, 1}},
                {{0, 0, 0}}
            }},
            
            {{
                {{0, 1, 0}},
                {{0, 1, 1}},
                {{0, 1, 0}}
            }},

            {{
                {{0, 0, 0}},
                {{1, 1, 1}},
                {{0, 1, 0}}
            }},

            {{
                {{0, 1, 0}},
                {{1, 1, 0}},
                {{0, 1, 0}}
            }}
        }};
    };
}

#endif
