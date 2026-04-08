extern unsigned char _code_end[];
extern unsigned char _data_start[];
extern unsigned char _data_end[];
extern unsigned char _bss_start[];
extern unsigned char _bss_end[];

void premjesti(void)
{
	unsigned char *src = _code_end;
	unsigned char *dst = _data_start;

	while (dst < _data_end)
		*dst++ = *src++;

	dst = _bss_start;
	while (dst < _bss_end)
		*dst++ = 0;
}
