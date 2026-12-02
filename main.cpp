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


void traverseTree(GMimeMessage *msg) {
	if (!msg) {
		return;
	}

	PartIterPtr iter {
		g_mime_part_iter_new(GMIME_OBJECT(msg))
	};

	int depth = 1;

	if (!iter) {
		throw std::runtime_error("Could not initialize MIME part iterator");
	}

	while (g_mime_part_iter_is_valid(iter.get())) {
		std::cout << "Depth: " << depth << "  Part:\n" 
		<< g_mime_part_iter_get_path(iter.get()) << "\n\n\n";

		if(!g_mime_part_iter_next(iter.get())) {
			break;
		}

		depth += 1;
	}
}



void importEmail(const std::string file_path) {
	GObjectPtr<GMimeStream> stream {
		g_mime_stream_file_open(file_path.c_str(), "r", nullptr)
	};
	if (!stream) {
		throw std::runtime_error("Failed to open message file: " + file_path);
	}

	GObjectPtr<GMimeParser> parser {
		g_mime_parser_new_with_stream(stream.get())
	};
	if (!parser){
		throw std::runtime_error("Failed to create GMime parser");
	}

	GObjectPtr<GMimeMessage> message {
		g_mime_parser_construct_message(parser.get(), nullptr)
	};
	if (!message) {
		throw std::runtime_error("Failed to parse message from file: " + file_path);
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

	// GMimeObject *body = g_mime_message_get_mime_part(message.get());
	// if (body) {
	// 	GCharPtr str{
	// 		g_mime_object_to_string(body, nullptr)
	// 	};
	// 	if (str) {
	// 		std::cout << "Body: " << str.get() << "\n----------------\n";
	// 	}
	// }

	traverseTree(message.get());
}


int main() {
	try {
		GMimeRuntime runtime;

		importEmail("INBOX_9875.eml");
		return 0;
	} catch (const std::exception &ex) {
		std::cerr << "Error: " << ex.what() << '\n';
		return 1;
	}
}
 