// Corrects the keyboard name an X server announces in _XKB_RULES_NAMES, as setxkbmap does.
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <xcb/xcb.h>

static int32_t announce(xcb_connection_t *c, int screen, const uint8_t *names, size_t len) {
    xcb_screen_iterator_t it = xcb_setup_roots_iterator(xcb_get_setup(c));
    while (screen-- > 0 && it.rem > 1) xcb_screen_next(&it);
    if (it.rem < 1) return -1;
    xcb_window_t root = it.data->root;
    static const char atom_name[] = "_XKB_RULES_NAMES";
    xcb_intern_atom_reply_t *a =
        xcb_intern_atom_reply(c, xcb_intern_atom(c, 1, sizeof(atom_name) - 1, atom_name), NULL);
    xcb_atom_t atom = a ? a->atom : XCB_ATOM_NONE;
    free(a);
    if (atom == XCB_ATOM_NONE) return -1;
    xcb_get_property_reply_t *now =
        xcb_get_property_reply(c, xcb_get_property(c, 0, root, atom, XCB_ATOM_STRING, 0, 256), NULL);
    if (!now) return -1;
    size_t now_len = (size_t)xcb_get_property_value_length(now);
    int same = now_len == len && memcmp(xcb_get_property_value(now), names, len) == 0;
    free(now);
    if (same) return 0;
    xcb_generic_error_t *e = xcb_request_check(
        c, xcb_change_property_checked(c, XCB_PROP_MODE_REPLACE, root, atom, XCB_ATOM_STRING, 8, (uint32_t)len, names));
    int32_t result = e ? -1 : 1;
    free(e);
    return result;
}

// 1 when the name changed, 0 when it was already right, -1 when there is no server to tell.
int32_t brainiac_announce_keyboard(const uint8_t *names, size_t len) {
    if (len == 0 || len > 1024) return -1;
    int screen = 0;
    xcb_connection_t *c = xcb_connect(NULL, &screen);
    int32_t result = xcb_connection_has_error(c) ? -1 : announce(c, screen, names, len);
    xcb_disconnect(c);
    return result;
}
