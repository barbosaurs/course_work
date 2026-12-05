typedef struct Text Text;
typedef struct Dates Dates;

int find_dates(Text *text, Dates *dates);

int compare_dates(const void *a, const void *b);

void print_dates(Dates *dates);

void free_dates(Dates *dates);