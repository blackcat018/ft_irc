NAME = ircserv

CXX = c++
CXXVERSION = -std=c++98
CXXFLAGS = -Wall -Werror -Wextra -pedantic


# STYLE AND COLORS
RED = \033[1;31m
GREEN = \033[1;32m
YELLOW = \033[1;33m
PURPLE = \033[1;34m
RESET = \033[0m

# SOURCES 
BUILD_DIR = build
HPP =	include/Config.hpp \
		include/Utils.hpp \
		include/SignalHandler.hpp \
		include/Exception.hpp \
		include/Server.hpp \
		include/Validator.hpp \
		include/Socket.hpp \
		include/Pollfd.hpp \
		include/PollfdManager.hpp \
		include/Logger.hpp \
		include/Connection.hpp \
		include/ConnectionService.hpp \
		include/ConnectionController.hpp \
		include/Client.hpp \
		include/ClientService.hpp \
		include/BufferingService.hpp \
		include/EventHandler.hpp \
		include/Channel.hpp \
		include/ChannelService.hpp \
		include/MessagingService.hpp \
		include/Messenger.hpp \
		include/ChatController.hpp \
		include/Bot.hpp \
		include/parser.hpp \
		include/Dispatch.hpp

MAIN =	srcs/server_channels/main.cpp \
		srcs/server_channels/Config.cpp \
		srcs/server_channels/Utils.cpp \
		srcs/server_channels/SignalHandler.cpp \
		srcs/server_channels/Exception.cpp \
		srcs/server_channels/Server.cpp \
		srcs/server_channels/Validator.cpp \
		srcs/server_channels/Socket.cpp \
		srcs/server_channels/Pollfd.cpp \
		srcs/server_channels/PollfdManager.cpp \
		srcs/server_channels/Logger.cpp \
		srcs/server_channels/Connection.cpp \
		srcs/server_channels/ConnectionService.cpp \
		srcs/server_channels/Client.cpp \
		srcs/server_channels/ClientService.cpp \
		srcs/server_channels/BufferingService.cpp \
		srcs/server_channels/EventHandler.cpp \
		srcs/server_channels/Channel.cpp \
		srcs/server_channels/ChannelService.cpp \
		srcs/server_channels/MessagingService.cpp \
		srcs/server_channels/ConnectionController.cpp \
		srcs/server_channels/Bot.cpp \
		srcs/server_channels/Messenger.cpp \
		srcs/server_channels/ChatController.cpp \
		srcs/parser/parser.cpp \
		srcs/parser/dispatcher.cpp \
		srcs/parser/Modes.cpp

SRCS = $(MAIN)

OBJS = $(SRCS:%.cpp=$(BUILD_DIR)/%.o)

all : $(NAME)

$(NAME) : $(OBJS)
	@printf "$(YELLOW) Building : $(PURPLE)%s$(RESET)\n" $@
	@$(CXX) $(CXXVERSION) $(CXXFLAGS) $(OBJS) -o $@

$(BUILD_DIR)/%.o: %.cpp $(HPP)
	@mkdir -p $(dir $@)
	@printf "$(YELLOW) Compile :  $(PURPLE)%s$(RESET)\n" $<
	@$(CXX) $(CXXVERSION) $(CXXFLAGS) -Iinclude -c $< -o $@

clean:
	@printf "$(YELLOW) remove :  $(PURPLE)%s$(RESET)\n" $(OBJS)
	@rm -fr $(OBJS) $(BUILD_DIR)

fclean: clean
	@printf "$(YELLOW) remove :  $(PURPLE)%s$(RESET)\n" $(OBJS)
	@rm -fr $(NAME)

PARAMS = 3334 wu-tang-1337

run : $(NAME)
	@printf "$(YELLOW) RUNNING :  $(PURPLE)./%s$(RESET)\n" $<
	@./$< $(PARAMS)

re : fclean all

.PHONY: all clean fclean re run