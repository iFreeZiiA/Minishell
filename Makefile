include mk/configs/Config.mk
include mk/configs/Colors.mk
include mk/configs/Sources.mk
include mk/Mandatory.mk
include mk/Bonus.mk
include mk/Clean.mk
include mk/Fclean.mk
include mk/Re.mk
include mk/Alearroy.mk
include mk/jjorda.mk

$(LIB) :
	@$(MAKE) -s -C $(DIR_LIBFT)
	@$(MAKE) -s -C $(DIR_LIBMS)

dir_utils :
	@mkdir -p $(UTL)
test: all
	@./test_all_commands.sh

.PHONY: test
