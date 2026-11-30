#ifndef MEDIA_H
#define MEDIA_H

void media_init(void);
void media_cleanup(void);
void media_set_cover_from_url(const char *url);
void media_fetch_itunes_art(const char *artist, const char *title);

#endif /* MEDIA_H */
