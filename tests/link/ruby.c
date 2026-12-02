/*
 * ruby.c: embed the Ruby interpreter of Ruby.framework (Ruby 1.8.6 on
 * 10.5, 1.8.7 on 10.6 and 10.7), so that the program links against the
 * stub of Ruby.framework. The extension headers rubyio.h and st.h are
 * included too.
 */
#include <Ruby/ruby.h>
#include <Ruby/rubyio.h>
#include <Ruby/st.h>
#include <Ruby/version.h>

/* Run one line of Ruby, and convert a number between C and Ruby. */
int main(void)
{
	VALUE n;
	long v;

	ruby_init();
	rb_eval_string("puts 'hello'");
	n = rb_funcall(INT2NUM(6), rb_intern("*"), 1, INT2NUM(7));
	v = NUM2LONG(n);
	ruby_finalize();
	return v == 42 && RUBY_VERSION_MAJOR == 1 ? 0 : 1;
}
