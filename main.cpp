#include <gmime/gmime.h>
#include <glib-object.h>
#include <iostream>
#include <memory>
#include <string>
#include <stdexcept>
#include <string_view>

struct GObjectUnref {
	template <typename T>
	void operator()(T * ptr) const noexcept {
		if(ptr != nullptr) {
			g_object_unref(ptr);
		}
	}
};

template <typename T>
using GObjectPtr = std::unique_ptr<T, GObjectUnref>;


struct GFree{
	void operator()(char* ptr) const noexcept
	{
		g_free(ptr);
	}
};

using GCharPtr = std::unique_ptr<char, GFree>;


struct PartIterDeleter
{
    void operator()(GMimePartIter* iter) const noexcept
    {
        g_mime_part_iter_free(iter);
    }
};

using PartIterPtr =
    std::unique_ptr<GMimePartIter, PartIterDeleter>;


class GMimeRuntime {
public:
    GMimeRuntime() {
        g_mime_init();
    }

    ~GMimeRuntime() {
        g_mime_shutdown();
    }

    GMimeRuntime(const GMimeRuntime&) = delete;
    GMimeRuntime& operator=(const GMimeRuntime&) = delete;
};


void traverseTree(GMimeObject *obj, int depth = 0) {
	if (!obj) {
		return;
	}

	PartIterPtr iter {
		g_mime_part_iter_new(obj)
	};

	if (!iter) {
		throw("Could not init iterator");
	}

	while (g_mime_part_iter_is_valid(iter.get())) {
		
	}
}



void importEmail(const std::string file_path) {
	GObjectPtr<GMimeStream> stream {
		g_mime_stream_file_open(file_path.c_str(), "r", nullptr)
	};
	if (!stream) {
		throw("Failed to create stream");
	}

	GObjectPtr<GMimeParser> parser {
		g_mime_parser_new_with_stream(stream.get())
	};
	if (!parser){
		throw("Failed to create parser");
	}

	GObjectPtr<GMimeMessage> message {
		g_mime_parser_construct_message(parser.get(), nullptr)
	};
	if (!message) {
		throw("Failed to parse message");
	}

	const char *subject = g_mime_message_get_subject(message.get());
	if(subject) {
		std::string_view view(subject);
		std::cout << "Subject: " << view << "\n------------------\n";
	}

	InternetAddressList *from = g_mime_message_get_from(message.get());
	if(from) {
		GCharPtr str {
			internet_address_list_to_string(from, nullptr, TRUE)
		};
		if (str) {
			std::cout << "Addresses: " << str.get() << "\n----------------\n";
		} else {
			std::cout << "Addresses: <failed to format address list>" << "\n----------------\n";
		}
	} else {
		std::cout << "Addresses: <none>" << "\n----------------\n";
	}

	InternetAddressList *to = g_mime_message_get_all_recipients(message.get());
	if(to) {
		GCharPtr str {
			internet_address_list_to_string(to, nullptr, TRUE)
		};
		if (str) {
			std::cout << "Addresses: " << str.get() << std::endl;
		} else {
			std::cout << "Addresses: <failed to format address list>" << "\n----------------\n";
		}
	} else {
		std::cout << "Addresses: <none>" << "\n----------------\n";
	}

	GMimeObject *body = g_mime_message_get_mime_part(message.get());
	if (body) {
		GCharPtr str{
			g_mime_object_to_string(body, nullptr)
		};
		if (str) {
			std::cout << "Body: " << str.get() << "\n----------------\n";
		}
	}
}


int main() {
	GMimeRuntime runtime;
	
	importEmail("INBOX_9615.eml");

	return 0;
}
 